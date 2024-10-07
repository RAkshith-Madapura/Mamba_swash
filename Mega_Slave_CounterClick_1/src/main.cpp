// #include <Arduino.h>
// #include <SPI.h>
// #include <LS7366R_Counter.h>  // Include the LS7366R Counter library
// #include <Encoder1.h>


// // Define the Chip Select (CS) pin for the LS7366R
// const int CS_PIN = 53;

// // Create an instance of the Counter class (as defined in the modified library)
// Counter counter(SPI, CS_PIN);

// const int I2C_address = 10;
// volatile long encoderValue = 0;
// volatile long lastUpdateTime = 0;

// Encoder1 i2c;      // instance of the Encoder1 class for i2c communication

// void onRequestHandler() {
//   i2c.SendData(encoderValue);
//   Serial.println(encoderValue);
// }

// void setup() {
//   // Initialize serial communication for debugging
//   Serial.begin(115200);
//   i2c.begin_slave(I2C_address);  // Initialize I2C communication for slave
//   Wire.onRequest(onRequestHandler);  // Register the onRequestHandler function to handle I2C requests

//   counter.begin();  // Begin SPI communication with the LS7366R counter

//   // Configure the LS7366R with advanced settings
//   // Quadrature x4 mode, free-running count mode, 32-bit counter size
//   counter.initAdvanced(COUNTER_4X_QUAD | COUNTER_FREE_RUN | COUNTER_INDEX_DISABLED | COUNTER_FILTER_CLOCK_DIV1,
//                        COUNTER_MODE_32 | COUNTER_ENABLE | COUNTER_FLAG_DISABLE);

//   // Clear the counter value to start from 0
//   counter.clearCntr();

//   Serial.println("LS7366R Counter Initialized and Configured");
// }

// void loop() {
//   // Read the current encoder count from the LS7366R counter
//   encoderValue = counter.readCntr();  // Use the readCntr() method to get the count value
// }



#include <Arduino.h>
#include <SPI.h>
#include <LS7366R_Counter.h>  // Include the LS7366R Counter library
#include <Encoder1.h>


// Define the Chip Select (CS) pin for the LS7366R
const int CS_PIN = 53;

// Create an instance of the Counter class (as defined in the modified library)
Counter counter(SPI, CS_PIN);

const int I2C_address = 10;
volatile long encoderValue = 0;
volatile long lastUpdateTime = 0;

Encoder1 i2c;      // instance of the Encoder1 class for i2c communication

void onRequestHandler() {
  i2c.SendData(encoderValue);
  Serial.println(encoderValue);
}

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(115200);
  i2c.begin_slave(I2C_address);  // Initialize I2C communication for slave
  Wire.onRequest(onRequestHandler);  // Register the onRequestHandler function to handle I2C requests

  counter.begin();  // Begin SPI communication with the LS7366R counter

  // Configure the LS7366R with advanced settings
  // Quadrature x4 mode, free-running count mode, 32-bit counter size
  counter.initAdvanced(COUNTER_4X_QUAD | COUNTER_FREE_RUN | COUNTER_INDEX_DISABLED | COUNTER_FILTER_CLOCK_DIV1,
                       COUNTER_MODE_32 | COUNTER_ENABLE | COUNTER_FLAG_DISABLE);

  // Clear the counter value to start from 0
  counter.clearCntr();

  Serial.println("LS7366R Counter Initialized and Configured");
}

void loop() {
  // Read the current encoder count from the LS7366R counter
  encoderValue = counter.readCntr();  // Use the readCntr() method to get the count value
  // Serial.print(">Encoder value:");
  // Serial.println(encoderValue);
}