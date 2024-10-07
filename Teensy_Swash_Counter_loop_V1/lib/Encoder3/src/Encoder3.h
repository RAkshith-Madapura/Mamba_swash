#ifndef ENCODER3_H
#define ENCODER3_H

#include <Arduino.h>
#include <Wire.h>

class Encoder3 {
  public:
    Encoder3();
    void begin_slave(int address);
    void begin_Master();
    void SendData(long data1);
    void ReadData(volatile long &Encoder_val);
    void RequestData(int address, int numBytes);

  private:
    int _address;
};

#endif