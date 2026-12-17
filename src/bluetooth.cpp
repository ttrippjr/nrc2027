#include "bluetooth.h"

#include <string.h>
#include <Arduino.h>
#include <bluefruit.h>

#define PACKET_OTHERPACKET_LEN          (19)
#define PACKET_BUTTON_LEN               (5)

//    READ_BUFSIZE            Size of the read buffer for incoming packets
#define READ_BUFSIZE                    (20)

/* Buffer to hold incoming characters */
uint8_t packetbuffer[READ_BUFSIZE+1];

/**************************************************************************/
/*!
    @brief  Casts the four bytes at the specified address to a float
*/
/**************************************************************************/
float parsefloat(uint8_t *buffer) 
{
  float f;
  memcpy(&f, buffer, 4);
  return f;
}

/**************************************************************************/
/*! 
    @brief  Prints a hexadecimal value in plain characters
    @param  data      Pointer to the byte data
    @param  numBytes  Data length in bytes
*/
/**************************************************************************/
void printHex(const uint8_t * data, const uint32_t numBytes)
{
  uint32_t szPos;
  for (szPos=0; szPos < numBytes; szPos++) 
  {
    Serial.print(F("0x"));
    // Append leading 0 for small values
    if (data[szPos] <= 0xF)
    {
      Serial.print(F("0"));
      Serial.print(data[szPos] & 0xf, HEX);
    }
    else
    {
      Serial.print(data[szPos] & 0xff, HEX);
    }
    // Add a trailing space if appropriate
    if ((numBytes > 1) && (szPos != numBytes - 1))
    {
      Serial.print(F(" "));
    }
  }
  Serial.println();
}

/**************************************************************************/
/*!
    @brief  Waits for incoming data and parses it
*/
/**************************************************************************/
uint8_t readPacket(BLEUart *ble_uart) 
{
  uint16_t replyidx = 0;

  memset(packetbuffer, 0, READ_BUFSIZE);

  // Loop to read available data from UART until the packet is complete
  while (ble_uart->available()) {
    char c = ble_uart->read();
    
    if (c == '!') {  // Reset packet when starting new packet
      replyidx = 0;
    }

    packetbuffer[replyidx] = c;
    replyidx++;

    // Optional: Check for specific packet length (e.g., button packet)
    if ((packetbuffer[1] == 'B') && (replyidx == PACKET_BUTTON_LEN)) {
      break;
    }

    if (replyidx >= READ_BUFSIZE) {
      break;  // Prevent overflow in case packet is too large
    }
  }

  packetbuffer[replyidx] = 0;  // Null-terminate the packet

  if (!replyidx)  // No data read or timeout
    return 0;

  if (packetbuffer[0] != '!')  // Check if packet starts with '!' (optional)
    return 0;

  // If no checksum, just return the length of the packet
  return replyidx;
}

void Bluetooth::println(const char* v) { bleuart.printf("%s\n", v); }
void Bluetooth::println(int v) { bleuart.printf("%d\n", v); }
void Bluetooth::println(float v) { bleuart.printf("%f\n", v); }

void Bluetooth::print(const char* v) { bleuart.printf("%s", v); }
void Bluetooth::print(int v) { bleuart.printf("%d", v); }
void Bluetooth::print(float v) { bleuart.printf("%f", v); }

void Bluetooth::startAdv(void)
{
  Serial.println("Show up on bluetooth...");

  Bluefruit.Advertising.clearData();
  Bluefruit.ScanResponse.clearData();


  // Advertising packet
  Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
  Bluefruit.Advertising.addTxPower();
  


  // Include the BLE UART (AKA 'NUS') 128-bit UUID
  Bluefruit.Advertising.addService(bleuart);

  // Secondary Scan Response packet (optional)
  // Since there is no room for 'Name' in Advertising packet
  Bluefruit.setName("CompetitionBot2");
  Bluefruit.ScanResponse.addName();


  /* Start Advertising
   * - Enable auto advertising if disconnected
   * - Interval:  fast mode = 20 ms, slow mode = 152.5 ms
   * - Timeout for fast mode is 30 seconds
   * - Start(timeout) with timeout = 0 will advertise forever (until connected)
   * 
   * For recommended advertising interval
   * https://developer.apple.com/library/content/qa/qa1931/_index.html   
   */
  //force disconnect from all connections
  for (uint16_t conn = 0; conn < BLE_MAX_CONNECTION; conn++) {
    if (Bluefruit.connected(conn)) {
      Bluefruit.disconnect(conn);
    }
  }

  Bluefruit.Advertising.restartOnDisconnect(true);
  Bluefruit.Advertising.setInterval(32, 244);    // in unit of 0.625 ms
  Bluefruit.Advertising.setFastTimeout(30);      // number of seconds in fast mode
  Bluefruit.Advertising.start(0);                // 0 = Don't stop advertising after n seconds  
}

void Bluetooth::begin(){
  Serial.println("Turning & Moving Test!");
  Serial.println(F("Adafruit Bluefruit52 Controller App Example"));
  Serial.println(F("-------------------------------------------"));

  Bluefruit.begin();
  Bluefruit.setTxPower(4);    // Check bluefruit.h for supported values

  // To be consistent OTA DFU should be added first if it exists
  bledfu.begin();

  // Configure and start the BLE Uart service
  bleuart.begin();

  // Set up and start advertising
  startAdv();

  Serial.println(F("Please use Adafruit Bluefruit LE app to connect in Controller mode"));
  Serial.println(F("Then activate/use the sensors, color picker, game controller, etc!"));
  Serial.println();  
}

ButtonPress Bluetooth::read() {
  //while (bleuart.available()) {

  uint8_t len = readPacket(&bleuart);  // Set timeout to 0 to prevent waiting

  if (len == 0) {
    //Serial.println("Okay we timed out, len is 0");
    // No packet or timeout (just skip to the next available data)
    return ButtonPress{0};
  }

  // Got a packet, process it!
  // printHex(packetbuffer, len);

  // Process Button packet (Example case)
  if (packetbuffer[1] == 'B') {
    uint8_t num = packetbuffer[2] - '0';
    bool pressed = packetbuffer[3] - '0';

    return ButtonPress{.num = num, .pressed = pressed, .is_valid = true};
  }

  return ButtonPress{0};

  //}
    
}