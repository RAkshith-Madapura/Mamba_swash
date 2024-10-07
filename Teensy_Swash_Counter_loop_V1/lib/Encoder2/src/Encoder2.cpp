#include "Encoder2.h"

Encoder2::Encoder2() {}

void Encoder2::begin_slave(int address) {
  Wire1.begin(address);  // Initialize the I2C communication with the specified address
}
void Encoder2::begin_Master()
{
  Wire1.begin();
}

void Encoder2::SendData(long data1)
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

  Wire1.write(byte0);
  Wire1.write(byte1);
  Wire1.write(byte2);
  Wire1.write(byte3);
  // Wire1.write(byte4);
  // Wire1.write(byte5);
  // Wire1.write(byte6);
  // Wire1.write(byte7);
}

void Encoder2::ReadData(volatile long &Encoder1_val)
{   
  if (Wire1.available() > 0) 
  {
    byte byte0 = Wire1.read();
    byte byte1 = Wire1.read();
    byte byte2 = Wire1.read();
    byte byte3 = Wire1.read();

    // byte byte4 = Wire1.read();
    // byte byte5 = Wire1.read();
    // byte byte6 = Wire1.read();
    // byte byte7 = Wire1.read();

    Encoder1_val = byte0 | (byte1 << 8) | (byte2 << 16) | (byte3 << 24);
    // TimeStamp = byte4 | (byte5 << 8) | (byte6 << 16) | (byte7 << 24);
  }
}

void Encoder2::RequestData(int address, int numBytes)
{
  Wire1.requestFrom(address, numBytes);
}