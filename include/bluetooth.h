#include <bluefruit.h>
#include <Wire.h>

#define B_UP (5)
#define B_DOWN (6)
#define B_LEFT (7)
#define B_RIGHT (8)

#ifndef BLUETOOTH_H
#define BLUETOOTH_H

class Robot;

uint8_t readPacket (BLEUart *ble_uart);
float   parsefloat (uint8_t *buffer);
void    printHex   (const uint8_t * data, const uint32_t numBytes);

// Packet buffer
extern uint8_t packetbuffer[];

struct ButtonPress{
  int num;
  bool pressed;
  bool is_valid;
};

class Bluetooth {
  private:
    // OTA DFU service
    BLEDfu bledfu;

    // Uart over BLE service
    BLEUart bleuart;
    void startAdv(void);
  public:
    Bluetooth() = default;

    void println(const char* v);
    void println(int v);
    void println(float v);
    
    void print(const char* v);
    void print(int v);
    void print(float v);

    void printf(const char* format, ...);

    void begin();
    ButtonPress read(void);
    

};

#endif
