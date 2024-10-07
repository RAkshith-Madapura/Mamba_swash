// #include "Encoder.h"
// //#include <Wire.h>

// Encoder::Encoder(int address) {
//   _address = address;
// }

// void Encoder::begin_slave() {
//   Wire.begin(_address);  // Initialize the I2C communication with the specified address
// }
// void Encoder::begin_Master()
// {
//   Wire.begin();
// }


// void Encoder::SendData(long data1, long data2)
// {
//   byte byte0 = data1 & 0xFF;         // Lowest byte
//   byte byte1 = (data1 >> 8) & 0xFF;  // Second lowest byte
//   byte byte2 = (data1 >> 16) & 0xFF; // Second highest byte
//   byte byte3 = (data1 >> 24) & 0xFF; // Highest byte

//   // Serialize data2
//   byte byte4 = data2 & 0xFF;         // Lowest byte
//   byte byte5 = (data2 >> 8) & 0xFF;  // Second lowest byte
//   byte byte6 = (data2 >> 16) & 0xFF; // Second highest byte
//   byte byte7 = (data2 >> 24) & 0xFF; // Highest byte

//   Wire.write(byte0);
//   Wire.write(byte1);
//   Wire.write(byte2);
//   Wire.write(byte3);
//   Wire.write(byte4);
//   Wire.write(byte5);
//   Wire.write(byte6);
//   Wire.write(byte7);
// }

// // long Encoder::ReadPosition()
// // {
// //   long Encoder_val = 0;
  
// //   byte byte0 = Wire.read();
// //   byte byte1 = Wire.read();
// //   byte byte2 = Wire.read();
// //   byte byte3 = Wire.read();

// //   Encoder_val = byte0 | (byte1 << 8) | (byte2 << 16) | (byte3 << 24);
// //   return Encoder_val;
  
// // }
// // long Encoder::ReadTimeStamp()
// // {
// //   long TimeStamp = 0;

// //   byte byte4 = Wire.read();
// //   byte byte5 = Wire.read();
// //   byte byte6 = Wire.read();
// //   byte byte7 = Wire.read();

// //   TimeStamp = byte4 | (byte5 << 8) | (byte6 << 16) | (byte7 << 24);
// //   return TimeStamp;
// // }

// void Encoder::ReadData(volatile long& Encoder_val, volatile long& TimeStamp)
// {   
//   if (Wire.available() > 0) 
//   {
//     byte byte0 = Wire.read();
//     byte byte1 = Wire.read();
//     byte byte2 = Wire.read();
//     byte byte3 = Wire.read();

//     byte byte4 = Wire.read();
//     byte byte5 = Wire.read();
//     byte byte6 = Wire.read();
//     byte byte7 = Wire.read();

//     Encoder_val = byte0 | (byte1 << 8) | (byte2 << 16) | (byte3 << 24);
//     TimeStamp = byte4 | (byte5 << 8) | (byte6 << 16) | (byte7 << 24);
//   }
// }

#include "Encoder1.h"

Encoder1::Encoder1() {}

void Encoder1::begin_slave(int address) {
  Wire.begin(address);  // Initialize the I2C communication with the specified address
}
void Encoder1::begin_Master()
{
  Wire.begin();
}


void Encoder1::SendData(long data1)
{
  byte byte0 = data1 & 0xFF;         // Lowest byte
  byte byte1 = (data1 >> 8) & 0xFF;  // Second lowest byte
  byte byte2 = (data1 >> 16) & 0xFF; // Second highest byte
  byte byte3 = (data1 >> 24) & 0xFF; // Highest byte

  // Serialize data2
  // byte byte4 = data2 & 0xFF;         // Lowest byte
  // byte byte5 = (data2 >> 8) & 0xFF;  // Second lowest byte
  // byte byte6 = (data2 >> 16) & 0xFF; // Second highest byte
  // byte byte7 = (data2 >> 24) & 0xFF; // Highest byte

  Wire.write(byte0);
  Wire.write(byte1);
  Wire.write(byte2);
  Wire.write(byte3);
  // Wire.write(byte4);
  // Wire.write(byte5);
  // Wire.write(byte6);
  // Wire.write(byte7);
}

void Encoder1::ReadData(volatile long& Encoder_val)
{   
  if (Wire.available() > 0) 
  {
    byte byte0 = Wire.read();
    byte byte1 = Wire.read();
    byte byte2 = Wire.read();
    byte byte3 = Wire.read();

    // byte byte4 = Wire.read();
    // byte byte5 = Wire.read();
    // byte byte6 = Wire.read();
    // byte byte7 = Wire.read();

    Encoder_val = byte0 | (byte1 << 8) | (byte2 << 16) | (byte3 << 24);
    //TimeStamp = byte4 | (byte5 << 8) | (byte6 << 16) | (byte7 << 24);
  }
}

void Encoder1::RequestData(int address, int numBytes)
{
  Wire.requestFrom(address, numBytes);
}