#include "Encoder3.h"

Encoder3::Encoder3() {}

void Encoder3::begin_slave(int address) {
  Wire2.begin(address);  // Initialize the I2C communication with the specified address
}
void Encoder3::begin_Master()
{
  Wire2.begin();
}


void Encoder3::SendData(long data1)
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

  Wire2.write(byte0);
  Wire2.write(byte1);
  Wire2.write(byte2);
  Wire2.write(byte3);
  // Wire2.write(byte4);
  // Wire2.write(byte5);
  // Wire2.write(byte6);
  // Wire2.write(byte7);
}

void Encoder3::RequestData(int address, int numBytes)
{
  Wire2.requestFrom(address, numBytes);
}

void Encoder3::ReadData(volatile long& Encoder2_val)
{   
  if (Wire2.available() > 0) 
  {
    byte byte0 = Wire2.read();
    byte byte1 = Wire2.read();
    byte byte2 = Wire2.read();
    byte byte3 = Wire2.read();

    // byte byte4 = Wire2.read();
    // byte byte5 = Wire2.read();
    // byte byte6 = Wire2.read();
    // byte byte7 = Wire2.read();

    Encoder2_val = byte0 | (byte1 << 8) | (byte2 << 16) | (byte3 << 24);
    //TimeStamp = byte4 | (byte5 << 8) | (byte6 << 16) | (byte7 << 24);
  }
}