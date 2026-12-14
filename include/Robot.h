// =============================================================================
// Robot.h  --  everything that makes the robot platform work.
//
// STUDENTS: you do not need to read or change anything in this file.
//
// This file must sit in the SAME FOLDER as the .ino sketch, and must only be
// #included from the .ino file (it is a "header-only" helper, so including it
// from a second .cpp file would create two copies of the robot's state).
//
// What the sketch gets to use:
//
//   robotSetup("Name");      call once in setup()
//   robotUpdate();           call first thing in loop()
//
//   getButton()              1-8, the most recent Bluefruit button (0 = none yet)
//   isPressed()              true while that button is being held down
//   newButtonEvent()         true only on the pass where a press/release arrived
//   isConnected()            true while the iPad is connected
//
//   getLeftDistance()        millimetres, or SENSOR_OUT_OF_RANGE (9999)
//   getFrontDistance()
//   getRightDistance()
//   printDistances()         prints left/front/right to the Serial Monitor
//
//   driveForward(speed)      speed: 0 (stopped) -> 100 (slow) -> 255 (full)
//   driveBackward(speed)
//   driveLeftForward(speed)  left wheel only
//   driveRightForward(speed) right wheel only
//   turnLeft(speed)
//   turnRight(speed)
//   stopMotors()
// =============================================================================
#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <Adafruit_MotorShield.h>
#include "Adafruit_VL53L1X.h"

// ---------------------------------------------------------------------------
// Constants the sketch is allowed to use
// ---------------------------------------------------------------------------
const int SENSOR_OUT_OF_RANGE = 9999;

// ---------------------------------------------------------------------------
// Everything in this namespace is private plumbing.
// ---------------------------------------------------------------------------
namespace RobotInternal {

// ---- BLE (Nordic UART Service, as used by the Bluefruit app) --------------
static const char *NUS_SERVICE_UUID = "6E400001-B5A3-F393-E0A9-E50E24DCCA9E";
static const char *NUS_RX_UUID      = "6E400002-B5A3-F393-E0A9-E50E24DCCA9E";
static const char *NUS_TX_UUID      = "6E400003-B5A3-F393-E0A9-E50E24DCCA9E";

static BLEServer         *pServer           = nullptr;
static BLECharacteristic *pTxCharacteristic = nullptr;
static volatile bool      deviceConnected   = false;

// Button presses arrive on the Bluetooth task, but the sketch runs on the
// loop() task.  A small queue hands each press/release across safely, so a
// quick tap (press + release close together) is never lost or half-read.
struct ButtonEvent {
  uint8_t btn;       // 1-8, or 0 meaning "release whatever was held"
  bool    pressed;
};
static QueueHandle_t buttonQueue = nullptr;

// State the sketch reads through getButton() / isPressed() / newButtonEvent()
static int  currentButton = 0;
static bool currentPressed = false;
static bool gotNewEvent    = false;

// ---- Motors ---------------------------------------------------------------
// NOTE: only the shield OBJECT is created here.  The motor pointers are
// fetched inside robotSetup(), after AFMS.begin(), so nothing depends on the
// order in which global variables happen to be initialised.
static Adafruit_MotorShield  AFMS;
static Adafruit_DCMotor     *motors[2] = { nullptr, nullptr };
static const int             MOTOR_PORT[2] = { 4, 1 };   // left = M4, right = M1
static const int             LEFT  = 0;
static const int             RIGHT = 1;

// Remember what each motor was last told, so that calling driveForward(200)
// on every pass of loop() does not flood the I2C bus with repeat commands.
static int lastDirection[2] = { -1, -1 };
static int lastSpeed[2]     = { -1, -1 };

static void setMotor(int side, uint8_t direction, int speed) {
  if (motors[side] == nullptr) return;          // robotSetup() not called yet
  speed = constrain(speed, 0, 255);
  if (speed != lastSpeed[side]) {
    motors[side]->setSpeed(speed);
    lastSpeed[side] = speed;
  }
  if ((int)direction != lastDirection[side]) {
    motors[side]->run(direction);
    lastDirection[side] = direction;
  }
}

// ---- Distance sensors -----------------------------------------------------
// Three VL53L1X sensors, each given a unique I2C address at startup so they
// can all live on the bus at the same time.
static const int NUM_SENSORS  = 3;
static const int SENSOR_LEFT  = 0;
static const int SENSOR_FRONT = 1;
static const int SENSOR_RIGHT = 2;

static const int     xshutPins[NUM_SENSORS]    = { A2, A1, A0 };
static const uint8_t SENSOR_ADDRS[NUM_SENSORS] = { 0x30, 0x31, 0x32 };

static Adafruit_VL53L1X sensors[NUM_SENSORS];
static int cachedDistances[NUM_SENSORS] = { SENSOR_OUT_OF_RANGE,
                                            SENSOR_OUT_OF_RANGE,
                                            SENSOR_OUT_OF_RANGE };

// Non-blocking: grabs a new reading from any sensor that has one ready.
static void updateSensors() {
  for (int i = 0; i < NUM_SENSORS; i++) {
    if (sensors[i].dataReady()) {
      int16_t d = sensors[i].distance();
      sensors[i].clearInterrupt();
      cachedDistances[i] = (d == -1) ? SENSOR_OUT_OF_RANGE : (int)d;
    }
  }
}

static void halt(const char *message) {
  Serial.println(message);
  while (1) delay(10);
}

static void setupSensors() {
  // Hold ALL sensors in reset, then wake them one at a time.  Each one boots
  // at the default address 0x29 and is immediately moved to its own address,
  // so the next one can boot at 0x29 without a clash.
  for (int i = 0; i < NUM_SENSORS; i++) {
    pinMode(xshutPins[i], OUTPUT);
    digitalWrite(xshutPins[i], LOW);
  }
  delay(10);

  for (int i = 0; i < NUM_SENSORS; i++) {
    digitalWrite(xshutPins[i], HIGH);   // release this sensor
    delay(20);                          // generous boot time

    // Write the new 7-bit address to register 0x0001.
    Wire.beginTransmission(0x29);
    Wire.write(0x00);
    Wire.write(0x01);
    Wire.write(SENSOR_ADDRS[i]);
    Wire.endTransmission();
    delay(5);

    // Make sure it answers at the new address before using the driver.
    Wire.beginTransmission(SENSOR_ADDRS[i]);
    if (Wire.endTransmission() != 0) {
      Serial.printf("  Sensor %d NOT found at 0x%X after address change", i, SENSOR_ADDRS[i]);
      halt(" -- check wiring.");
    }

    if (!sensors[i].begin(SENSOR_ADDRS[i], &Wire)) {
      Serial.printf("  Sensor %d begin() FAILED", i);
      halt(" -- check wiring.");
    }

    sensors[i].setTimingBudget(50);     // must be set BEFORE ranging starts
    delay(5);
    sensors[i].startRanging();

    Serial.printf("  Sensor %d OK at 0x%X\n", i, SENSOR_ADDRS[i]);
  }
  Serial.println("All distance sensors ready.");
}

// ---- BLE callbacks ----------------------------------------------------------
class ServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pSrv) override {
    deviceConnected = true;
    Serial.println(">>> iPad connected!");
  }
  void onDisconnect(BLEServer *pSrv) override {
    deviceConnected = false;
    Serial.println(">>> iPad disconnected -- waiting for reconnect...");

    // Safety: if the link drops while a button is held, the "release" message
    // will never arrive.  Fake one so the robot does not drive away.
    ButtonEvent ev = { 0, false };
    if (buttonQueue) xQueueSend(buttonQueue, &ev, 0);

    BLEDevice::startAdvertising();
  }
};

class RxCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pChar) override {
    auto val = pChar->getValue();
    const char *data = val.c_str();
    int len = (int)val.length();

    // Bluefruit button packet, 5 bytes:  '!' 'B' <'1'-'8'> <'0'|'1'> <checksum>
    // One write can carry more than one packet.
    int idx = 0;
    while (idx + 4 < len) {
      char start   = data[idx];
      char type    = data[idx + 1];
      int  btn     = data[idx + 2] - '0';
      bool pressed = data[idx + 3] == '1';
      idx += 5;

      if (start != '!' || type != 'B' || btn < 1 || btn > 8) continue;

      ButtonEvent ev = { (uint8_t)btn, pressed };
      if (buttonQueue) xQueueSend(buttonQueue, &ev, 0);
    }
  }
};

static void setupBLE(const char *robotName) {
  BLEDevice::init(robotName);

  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new ServerCallbacks());

  BLEService *pService = pServer->createService(NUS_SERVICE_UUID);

  pTxCharacteristic = pService->createCharacteristic(
    NUS_TX_UUID,
    BLECharacteristic::PROPERTY_NOTIFY
  );
  pTxCharacteristic->addDescriptor(new BLE2902());

  BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(
    NUS_RX_UUID,
    BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR
  );
  pRxCharacteristic->setCallbacks(new RxCallbacks());

  pService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(NUS_SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);
  BLEDevice::startAdvertising();

  BLEAdvertisementData scanData;
  uint8_t mfgData[] = { 0x22, 0x08, 0x00 };
  scanData.setManufacturerData(
    std::string((char *)mfgData, sizeof(mfgData))
  );
  pAdvertising->setScanResponseData(scanData);

  Serial.printf("Advertising as \"%s\" -- open the Bluefruit app to connect.\n", robotName);
}

}  // namespace RobotInternal

// =============================================================================
// PUBLIC FUNCTIONS -- these are what the sketch calls.
// =============================================================================

// ---- Call once from setup() -------------------------------------------------
// The order in here matters:  Serial -> motor shield -> I2C speed -> sensors
// -> button queue -> Bluetooth.  Keeping it in one function is what guarantees
// everything is initialised in the right sequence.
inline void robotSetup(const char *robotName) {
  using namespace RobotInternal;

  Serial.begin(115200);
  while (!Serial && millis() < 3000) delay(10);

  if (!AFMS.begin()) halt("Motor Shield not found -- check wiring.");
  motors[LEFT]  = AFMS.getMotor(MOTOR_PORT[LEFT]);
  motors[RIGHT] = AFMS.getMotor(MOTOR_PORT[RIGHT]);
  Serial.println("Motor Shield ready.");

  // 100 kHz is more reliable than 400 kHz across varying cable lengths
  Wire.begin();
  Wire.setClock(100000);

  setupSensors();
  Serial.printf("Free heap after sensor init: %d bytes\n\n", ESP.getFreeHeap());

  // The queue must exist BEFORE Bluetooth starts, because a button press can
  // arrive the moment the iPad connects.
  buttonQueue = xQueueCreate(16, sizeof(ButtonEvent));

  setupBLE(robotName);
  Serial.printf("Free heap after BLE init:    %d bytes\n\n", ESP.getFreeHeap());

  // Pause so the messages above can be read before loop() starts printing.
  delay(3000);
  Serial.println("Entering loop()...");
}

// ---- Call first thing in loop() ---------------------------------------------
// Refreshes the distance readings and picks up at most ONE button event, so
// the sketch's if-statements get a chance to react to every press and release.
inline void robotUpdate() {
  using namespace RobotInternal;

  updateSensors();

  gotNewEvent = false;
  ButtonEvent ev;
  if (buttonQueue && xQueueReceive(buttonQueue, &ev, 0) == pdTRUE) {
    if (ev.btn != 0) currentButton = ev.btn;
    currentPressed = ev.pressed;
    gotNewEvent    = true;
  }
}

// ---- Bluetooth controller ---------------------------------------------------
inline int  getButton()      { return RobotInternal::currentButton; }
inline bool isPressed()      { return RobotInternal::currentPressed; }
inline bool newButtonEvent() { return RobotInternal::gotNewEvent; }
inline bool isConnected()    { return RobotInternal::deviceConnected; }

// ---- Distance sensors (millimetres) -------------------------------------------
inline int getLeftDistance()  { return RobotInternal::cachedDistances[RobotInternal::SENSOR_LEFT]; }
inline int getFrontDistance() { return RobotInternal::cachedDistances[RobotInternal::SENSOR_FRONT]; }
inline int getRightDistance() { return RobotInternal::cachedDistances[RobotInternal::SENSOR_RIGHT]; }

// Prints "left  front  right" about five times a second (printing on every
// single pass of loop() floods the Serial Monitor and slows the robot down).
inline void printDistances() {
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint < 200) return;
  lastPrint = millis();
  Serial.printf("%d\t%d\t%d\n", getLeftDistance(), getFrontDistance(), getRightDistance());
}

// ---- Motors -------------------------------------------------------------------
// speed: 0 (stopped) -> 100 (slow) -> 200 (medium) -> 255 (full speed)
inline void driveForward(int speed) {
  RobotInternal::setMotor(RobotInternal::LEFT,  FORWARD, speed);
  RobotInternal::setMotor(RobotInternal::RIGHT, FORWARD, speed);
}
inline void driveBackward(int speed) {
  RobotInternal::setMotor(RobotInternal::LEFT,  BACKWARD, speed);
  RobotInternal::setMotor(RobotInternal::RIGHT, BACKWARD, speed);
}
inline void driveLeftForward(int speed) {
  RobotInternal::setMotor(RobotInternal::LEFT,  FORWARD, speed);
}
inline void driveRightForward(int speed) {
  RobotInternal::setMotor(RobotInternal::RIGHT, FORWARD, speed);
}
inline void turnLeft(int speed) {
  RobotInternal::setMotor(RobotInternal::LEFT,  BACKWARD, speed);
  RobotInternal::setMotor(RobotInternal::RIGHT, FORWARD,  speed);
}
inline void turnRight(int speed) {
  RobotInternal::setMotor(RobotInternal::LEFT,  FORWARD,  speed);
  RobotInternal::setMotor(RobotInternal::RIGHT, BACKWARD, speed);
}
inline void stopMotors() {
  RobotInternal::setMotor(RobotInternal::LEFT,  RELEASE, 0);
  RobotInternal::setMotor(RobotInternal::RIGHT, RELEASE, 0);
}
