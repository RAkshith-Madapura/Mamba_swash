// #include <Arduino.h>
// #include <SPI.h>
// #include <LS7366R_Counter.h>  // Include the LS7366R Counter library

// // Define Chip Select (CS) pins for each LS7366R on SP
// const int CS_PIN1 = 36;   // Counter 1 on SPI
// const int CS_PIN2 = 37;   // Counter 2 on SPI
// const int CS_PIN3 = 0;    // Counter 3 on SPI1

// // Create instances of the Counter class for each counter
// Counter counter1(SPI, CS_PIN1);
// Counter counter2(SPI, CS_PIN2);
// Counter counter3(SPI1, CS_PIN3);  // using SPI1 for the third counter

// const int pwmPin1 = 22;
// const int dirPin1 = 23;

// const int pwmPin2 = 19;
// const int dirPin2 = 18;

// const int pwmPin3 = 14;
// const int dirPin3 = 15;

// float speed1 = 0;
// float speed2 = 0;
// float speed3 = 0;

// //Motor 1 
// volatile long Encoder_val1 = 0;
// long LastTime1 = 0;
// float Prev_Error1 = 0.0;
// float Final_pos1 = 0.0;
// float integral1 = 0;
// float Current_pos_deg1 = 0.0;

// //Motor 2
// volatile long Encoder_val2 = 0;
// long LastTime2 = 0;
// float Prev_Error2 = 0.0;
// float Final_pos2 = 0.0;
// float integral2 = 0;
// float Current_pos_deg2 = 0.0;

// //Motor 3
// volatile long Encoder_val3 = 0;
// long LastTime3 = 0;
// float Prev_Error3 = 0.0;
// float Final_pos3 = 0.0;
// float integral3 = 0;
// float Current_pos_deg3 = 0.0;

// //PID constants
// float Kp = 100, Ki = 0.00, Kd = 1.45; //(Kp,Ki,Kd) :: (11.0,0.01,0.26), (11.0, 0.01, 0.3275)

// long currentTime = 0;

// // Lines per revolution (motor 3 : 24.3) (motor 1 : 26.0) (motor 2: 24.5)
// float lpr1 = 52.0;
// float lpr2 = 52.0;  
// float lpr3 = 52.0;

// float Motor_gearRatio = 174;  // Gearbox ratio
// float ring_gear_ratio = 4;   
// float tolerance = 0.5;  // Define a tolerance for reaching the target position
// int Target_position_Index = 0;  // Keeps track of the current position

// // Define the fixed positions for each motor
// float Target_positions[6][3] = {
//     {0.0, 0.0, 0.0},       // Position 1 (A)
//     {0.0, -180.0, 180.0},    // Position 2 (B)
//     {90.0, -180.0, 90.0},  // Position 3 (C)
//     {180.0, -180.0, 0.0},  // Position 4 (D)
//     {270.0, -180.0, -90.0},   // Position 5 (X)
//     {0.0, -180.0 ,180.0},
// };

// float PID(long Encoder_value, float Final_Pos, long &TimeStamp, long &LastTime, float &Prev_Error, float &integral, float lpr);
// void RunMotor(float pwm, int dirpin, int pwmpin);
// void To_degrees(volatile long &Encoder_value, float &Current_pos_deg, float lpr);
// bool ReachedPosition(float Current_pos_deg, float Target_pos, float tolerance);

// void setup()
// {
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

//   pinMode(pwmPin1, OUTPUT);
//   pinMode(dirPin1, OUTPUT);
//   pinMode(pwmPin2, OUTPUT);
//   pinMode(dirPin2, OUTPUT);
//   pinMode(pwmPin3, OUTPUT);
//   pinMode(dirPin3, OUTPUT);
// }

// void loop()
// {
//   Encoder_val1 = counter1.readCntr();
//   long current_time1 = millis();
//   To_degrees(Encoder_val1, Current_pos_deg1, lpr1);
//   delay(1);

//   Encoder_val2 = counter2.readCntr();
//   long current_time2 = millis();
//   To_degrees(Encoder_val2, Current_pos_deg2, lpr2);
//   delay(1);

//   Encoder_val3 = counter3.readCntr();
//   long current_time3 = millis();
//   To_degrees(Encoder_val3, Current_pos_deg3, lpr3);

//     // Set the final positions for each motor from the Target_positions array
//   Final_pos1 = Target_positions[Target_position_Index][0];
//   Final_pos2 = Target_positions[Target_position_Index][1];
//   Final_pos3 = Target_positions[Target_position_Index][2];

//   // Calculate PID outputs for each motor
//   speed1 = PID(Encoder_val1, Final_pos1, current_time1, LastTime1, Prev_Error1, integral1, lpr1);
//   speed2 = PID(Encoder_val2, Final_pos2, current_time2, LastTime2, Prev_Error2, integral2, lpr2);
//   speed3 = PID(Encoder_val3, Final_pos3, current_time3, LastTime3, Prev_Error3, integral3, lpr3);

//   // Run the motors
//   RunMotor(speed1, dirPin1, pwmPin1);
//   RunMotor(speed2, dirPin2, pwmPin2);
//   RunMotor(speed3, dirPin3, pwmPin3);

//     // Check if all motors have reached their target positions
//   if (ReachedPosition(Current_pos_deg1, Final_pos1, tolerance) &&
//       ReachedPosition(Current_pos_deg2, Final_pos2, tolerance) &&
//       ReachedPosition(Current_pos_deg3, Final_pos3, tolerance)) 
//   {
//       RunMotor(0, dirPin1, pwmPin1);
//       RunMotor(0, dirPin2, pwmPin2);
//       RunMotor(0, dirPin3, pwmPin3);
//     // Move to the next position set
//     Target_position_Index++;
//     if (Target_position_Index >= 6) {
//       Target_position_Index = 0;  // Loop back to the first position set
//     }
//     // Print debug information
//     Serial.print(">Current Position 1: ");
//     Serial.println(Current_pos_deg1);

//     Serial.print(">Current Position 2: ");
//     Serial.println(Current_pos_deg2);

//     Serial.print(">Current Position 3: ");
//     Serial.println(Current_pos_deg3);

//     // Serial.print(">Current Position encoder 1: ");
//     // Serial.println(Encoder_val1);
//     // Serial.print(">Current Position encoder 2: ");
//     // Serial.println(Encoder_val2);
//     // Serial.print(">Current Position encoder 3: ");
//     // Serial.println(Encoder_val3);

//     Serial.print(">PWM 1: ");
//     Serial.println(speed1);

//     Serial.print(">PWM 2: ");
//     Serial.println(speed2);

//     Serial.print(">PWM 3: ");
//     Serial.println(speed3);

//     delay(3000);  // Add a small delay before moving to the next position
//   }
  
//   // Print debug information
//   Serial.print(">Current Position 1: ");
//   Serial.println(Current_pos_deg1);

//   Serial.print(">Current Position 2: ");
//   Serial.println(Current_pos_deg2);

//   Serial.print(">Current Position 3: ");
//   Serial.println(Current_pos_deg3);

//   // Serial.print(">Current Position encoder 1: ");
//   // Serial.println(Encoder_val1);
//   // Serial.print(">Current Position encoder 2: ");
//   // Serial.println(Encoder_val2);
//   // Serial.print(">Current Position encoder 3: ");
//   // Serial.println(Encoder_val3);

//   Serial.print(">PWM 1: ");
//   Serial.println(speed1);

//   Serial.print(">PWM 2: ");
//   Serial.println(speed2);

//   Serial.print(">PWM 3: ");
//   Serial.println(speed3);

//   Serial.print(">Target index:");
//   Serial.println(Target_position_Index);

//   delay(10); 

// }

// float PID(volatile long Encoder_value, float Final_Pos, long &TimeStamp, long &LastTime, float &Prev_Error, float &integral, float lpr) {
//   float Current_Pos_Deg = (Encoder_value * 360.0) / (lpr * Motor_gearRatio * ring_gear_ratio);
//   float error = Final_Pos - Current_Pos_Deg;
//   float dt = (TimeStamp - LastTime)/1000.0;
//   LastTime = TimeStamp;

//   float P = Kp * error;

//   integral += error * dt;
//   float I = Ki * integral;

//   float derivative = (error - Prev_Error) / dt;
//   float D = Kd * derivative;

//   float Output = P + I + D;
//   Prev_Error = error;

//   return Output;
// }

// void RunMotor(float pwm, int dirpin, int pwmpin) {
//   if (pwm > 0) {
//     digitalWrite(dirpin, LOW);  // Clockwise rotation
//   } else {
//     digitalWrite(dirpin, HIGH);   // Counter-clockwise rotation
//   }
//   pwm = constrain(abs(pwm), 8.0, 255);
//   analogWrite(pwmpin, pwm);
// }

// void To_degrees(volatile long &Encoder_value, float &Current_pos_deg, float lpr) {
//   Current_pos_deg = (Encoder_value * 360.0) / (lpr * Motor_gearRatio * ring_gear_ratio);
// }

// bool ReachedPosition(float Current_pos_deg, float Target_pos, float tolerance) {
//   return abs(Current_pos_deg - Target_pos) <= tolerance;
// }



// ############################################################################################
// ############################################################################################
// ############################################################################################


#include <Arduino.h>
#include <SPI.h>

// Define Chip Select (CS) pins for each LS7366R counter
const int CS_PIN_1 = 22;  // Counter 1
const int CS_PIN_2 = 21;  // Counter 2
const int CS_PIN_3 = 20;  // Counter 3

// Define SPI clock speed (adjust based on your requirements)
const uint32_t SPI_CLOCK = 15000000;  

// Define commands for LS7366R
const byte CLEAR_COUNTER = 0x20;  // Command to clear counter
const byte READ_COUNTER = 0x60;   // Command to read counter
const byte WRITE_MDR0 = 0x88;     // Command to write to MDR0 register
const byte WRITE_MDR1 = 0x90;     // Command to write to MDR1 register

// Define SPI settings (Clock speed, MSB first, SPI mode 0)
SPISettings spiSettings(SPI_CLOCK, MSBFIRST, SPI_MODE0);

// Function to initialize a counter (set MDR0 and MDR1)
void initCounter(int csPin) {
  // Select the counter by pulling the CS pin low
  digitalWrite(csPin, LOW);

  // Begin SPI transaction with the desired settings
  SPI1.beginTransaction(spiSettings);

  // Write to MDR0 (configure quadrature mode, etc.)
  SPI1.transfer(WRITE_MDR0);  // Command to write MDR0
  SPI1.transfer(0x03);        // Configure for 4x quadrature mode

  // Write to MDR1 (set counter to 32-bit mode)
  SPI1.transfer(WRITE_MDR1);  // Command to write MDR1
  SPI1.transfer(0x00);        // 32-bit counter, free-running mode

  // Clear the counter to start from 0
  SPI1.transfer(CLEAR_COUNTER);  // Clear the counter

  // End the SPI transaction
  SPI1.endTransaction();

  // Deselect the counter by pulling the CS pin high
  digitalWrite(csPin, HIGH);
}

// Function to read the current value of the counter
long readCounter(int csPin) {
  long counterValue = 0;

  // Select the counter by pulling the CS pin low
  digitalWrite(csPin, LOW);

  // Begin SPI transaction with the desired settings
  SPI1.beginTransaction(spiSettings);

  // Send the read counter command
  SPI1.transfer(READ_COUNTER);

  // Read 4 bytes of the counter value (32-bit value)
  for (int i = 0; i < 4; i++) {
    counterValue = (counterValue << 8) | SPI1.transfer(0x00);
  }

  // End the SPI transaction
  SPI1.endTransaction();

  // Deselect the counter by pulling the CS pin high
  digitalWrite(csPin, HIGH);

  return counterValue;
}