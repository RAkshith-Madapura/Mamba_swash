// //##############################################################################################################
// // Just using counter library V1
// //##############################################################################################################

// #include <Arduino.h>
// #include <SPI.h>
// #include <LS7366R_Counter.h>  // Include the LS7366R Counter library

// // Define Chip Select (CS) pins for each LS7366R on SPI
// const int CS_PIN1 = 37;  // Counter 1 on SPI
// const int CS_PIN2 = 36;   // Counter 2 on SPI

// // Define Chip Select (CS) pin for LS7366R on SPI1
// const int CS_PIN3 = 0;   // Counter 3 on SPI1

// // Create instances of the Counter class for each counter
// Counter counter1(SPI, CS_PIN1);
// Counter counter2(SPI, CS_PIN2);
// Counter counter3(SPI1, CS_PIN3);  // Note using SPI1 for the third counter

// void setup() {
//   Serial.begin(115200);

//   // Begin SPI communication and configure each LS7366R counter on SPI
//   counter1.begin();
//   counter2.begin();
//   // Configure counters on SPI
//   counter1.initAdvanced(COUNTER_4X_QUAD | COUNTER_FREE_RUN | COUNTER_INDEX_DISABLED | COUNTER_FILTER_CLOCK_DIV1,
//                         COUNTER_MODE_32 | COUNTER_ENABLE | COUNTER_FLAG_DISABLE);
//   counter2.initAdvanced(COUNTER_4X_QUAD | COUNTER_FREE_RUN | COUNTER_INDEX_DISABLED | COUNTER_FILTER_CLOCK_DIV1,
//                         COUNTER_MODE_32 | COUNTER_ENABLE | COUNTER_FLAG_DISABLE);

//   // Begin SPI1 communication and configure the LS7366R counter on SPI1
//   counter3.begin();
//   // Configure counter on SPI1
//   counter3.initAdvanced(COUNTER_4X_QUAD | COUNTER_FREE_RUN | COUNTER_INDEX_DISABLED | COUNTER_FILTER_CLOCK_DIV1,
//                        COUNTER_MODE_32 | COUNTER_ENABLE | COUNTER_FLAG_DISABLE);

//   // Clear the counter values to start from 0
//   counter1.clearCntr();
//   counter2.clearCntr();
//   counter3.clearCntr();

//   Serial.println("All LS7366R Counters Initialized and Configured");
// }

// void loop() {
//   // Read the current encoder counts from each LS7366R counter
//   long count1 = counter1.readCntr();
//   long count2 = counter2.readCntr();
//   long count3 = counter3.readCntr();

//   // Print the count values to the Serial Monitor for debugging
//   Serial.print(">Encoder Count 1: ");
//   Serial.println(count1 / 4.0);
//   Serial.print(">Encoder Count 2: ");
//   Serial.println(count2 / 4.0);
//   Serial.print(">Encoder Count 3: ");
//   Serial.println(count3 / 4.0);

//   // Delay for 500 milliseconds before the next read
//   delay(50);
// }

// //##############################################################################################################
// // Just using counter library V2
// //##############################################################################################################

// #include <Arduino.h>
// #include <SPI.h>
// #include <LS7366R_Counter.h>  // Include the LS7366R Counter library

// // Define Chip Select (CS) pins for each LS7366R on SPI
// const int CS_PIN1 = 10;  // Counter 1 on SPI
// const int CS_PIN2 = 9;   // Counter 2 on SPI

// // Define Chip Select (CS) pin for LS7366R on SPI1
// const int CS_PIN3 = 8;   // Counter 3 on SPI1

// // Create instances of the Counter class for each counter
// Counter counter1(SPI, CS_PIN1);
// Counter counter2(SPI, CS_PIN2);
// Counter counter3(SPI1, CS_PIN3);  // Using SPI1 for the third counter

// void setup() {
//   Serial.begin(115200);
  
//   // Initialize SPI buses
//   // SPI.begin();  // Initialize the SPI bus for counter1 and counter2
//   // SPI1.begin(); // Initialize the SPI1 bus for counter3

//   // Set up CS pins
//   pinMode(CS_PIN1, OUTPUT);
//   pinMode(CS_PIN2, OUTPUT);
//   pinMode(CS_PIN3, OUTPUT);

//   // Deactivate all CS lines (set them high)
//   digitalWrite(CS_PIN1, HIGH);
//   digitalWrite(CS_PIN2, HIGH);
//   digitalWrite(CS_PIN3, HIGH);

//   // Begin communication and configure each LS7366R counter
//   counter1.begin();
//   counter1.initAdvanced(COUNTER_4X_QUAD | COUNTER_FREE_RUN | COUNTER_INDEX_DISABLED | COUNTER_FILTER_CLOCK_DIV1,
//                         COUNTER_MODE_32 | COUNTER_ENABLE | COUNTER_FLAG_DISABLE);
//   counter1.clearCntr();

//   counter2.begin();
//   counter2.initAdvanced(COUNTER_4X_QUAD | COUNTER_FREE_RUN | COUNTER_INDEX_DISABLED | COUNTER_FILTER_CLOCK_DIV1,
//                         COUNTER_MODE_32 | COUNTER_ENABLE | COUNTER_FLAG_DISABLE);
//   counter2.clearCntr();

//   counter3.begin();
//   counter3.initAdvanced(COUNTER_4X_QUAD | COUNTER_FREE_RUN | COUNTER_INDEX_DISABLED | COUNTER_FILTER_CLOCK_DIV1,
//                        COUNTER_MODE_32 | COUNTER_ENABLE | COUNTER_FLAG_DISABLE);
//   counter3.clearCntr();

//   Serial.println("All LS7366R Counters Initialized and Configured");
// }

// void loop() {
//   // Read the current encoder counts from each LS7366R counter
//   long count1 = counter1.readCntr();
//   long count2 = counter2.readCntr();
//   long count3 = counter3.readCntr();

//   // Print the count values to the Serial Monitor for debugging
//   Serial.print(">Encoder Count 1: ");
//   Serial.println(count1 / 4.0); // Division by 4 depends on your encoder configuration
//   Serial.print(">Encoder Count 2: ");
//   Serial.println(count2 / 4.0);
//   Serial.print(">Encoder Count 3: ");
//   Serial.println(count3 / 4.0);

//   // Delay for 500 milliseconds before the next read
//   delay(500);
// }

//##############################################################################################################
// Just using counter library
//##############################################################################################################
#include <SPI.h>
#include <LS7366R_Counter.h>  // Include the LS7366R Counter library
#include <Arduino.h>

// Define the Chip Select (CS) pin for the LS7366R
const int CS_PIN = 0;

// Create an instance of the Counter class (as defined in the modified library)
Counter counter(SPI1, CS_PIN);

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(115200);

  // Begin SPI communication with the LS7366R counter
  counter.begin();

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
  long count = counter.readCntr();  // Use the readCntr() method to get the count value

  Serial.print(">Encoder Count: ");
  Serial.println(count);

  delay(10);
}

//##############################################################################################################
// Just using the SPI library
//##############################################################################################################
// #include <Arduino.h>
// #include <SPI.h>

// // Pin Definitions
// #define CS_PIN 5  // Chip Select pin for the LS7366R

// // SPI Settings
// SPISettings spiSettings(10000000, MSBFIRST, SPI_MODE0);
// void sendCommand(byte command);

// void setup() {
//   Serial.begin(115200);
//   pinMode(CS_PIN, OUTPUT);
//   digitalWrite(CS_PIN, HIGH);  // Deselect the LS7366R

//   // Initialize SPI
//   SPI1.begin();

//   // Reset and configure the LS7366R
//   sendCommand(0x88);  // Clear CNTR
//   sendCommand(0x90);  // Clear STR
//   sendCommand(0x82);  // Write to MDR0: x4 count mode, free-running count, no index, async index
//   sendCommand(0x83);  // Write to MDR1: 4-byte counter mode, enable count
// }

// void loop() {
//   digitalWrite(CS_PIN, LOW);
//   SPI1.beginTransaction(spiSettings);
//   SPI1.transfer(0x60);  // Read command for counter
//   unsigned long count = SPI1.transfer(0x00);  // Read 4 bytes of count
//   count = (count << 8) | SPI1.transfer(0x00);
//   count = (count << 8) | SPI1.transfer(0x00);
//   count = (count << 8) | SPI1.transfer(0x00);
//   SPI1.endTransaction();
//   digitalWrite(CS_PIN, HIGH);

//   Serial.print(">Count: ");
//   Serial.println(count);
//   delay(5);
// }

// void sendCommand(byte command) {
//   digitalWrite(CS_PIN, LOW);
//   SPI1.beginTransaction(spiSettings);
//   SPI1.transfer(command);
//   SPI1.endTransaction();
//   digitalWrite(CS_PIN, HIGH);
// }

