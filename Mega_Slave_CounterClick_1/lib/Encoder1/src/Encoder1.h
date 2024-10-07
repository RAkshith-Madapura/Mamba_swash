// #ifndef ENCODER_H
// #define ENCODER_H

// #include <Arduino.h>
// #include <Wire.h>

// class Encoder {
//   public:
//     Encoder(int address);
//     void begin_slave();
//     void begin_Master();
//     // long ReadPosition();
//     // long ReadTimeStamp();
//     void SendData(long data1, long data2);
//     void ReadData(volatile long &Encoder_val, volatile long &TimeStamp);

//   private:
//     int _address;
// };

// #endif

#ifndef ENCODER1_H
#define ENCODER1_H

#include <Arduino.h>
#include <Wire.h>

class Encoder1 {
  public:
    Encoder1();
    void begin_slave(int address);
    void begin_Master();
    void SendData(long data1);
    void ReadData(volatile long &Encoder_val);
    void RequestData(int address, int numBytes);

  private:
    int _address;
};

#endif