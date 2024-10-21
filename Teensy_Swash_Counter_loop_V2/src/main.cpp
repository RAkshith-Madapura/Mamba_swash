#include <Arduino.h>
#include <SPI.h>
#include <EEPROM.h>

// #############################################################################################################################
// Pin definations for drivers 
// #############################################################################################################################

// const int pwmPin1 = 5;
// const int dirPin1 = 4;

// const int pwmPin2 = 6;
// const int dirPin2 = 7;

// const int pwmPin3 = 9;
// const int dirPin3 = 8;

const int pwmPin1 = 9;
const int dirPin1 = 10;

const int pwmPin2 = 8;
const int dirPin2 = 7;

const int pwmPin3 = 5;
const int dirPin3 = 6;

float speed1 = 0;
float speed2 = 0;
float speed3 = 0;

// #############################################################################################################################
// Define constants
// #############################################################################################################################

const int UPDATE_INTERVAL = 5000; // 10 seconds
const float LINES_PER_REVOLUTION = 52.0;
const float MOTOR_GEAR_RATIO = 174;
const float RING_GEAR_RATIO = 4;
const float PID_KP = 20.0;
const float PID_KI = 0.00;
const float PID_KD = 1.5;
const float PWM_MIN = 0.0;
const float PWM_MAX = 255;
unsigned long  currentTime = 0;
unsigned long lastUpdateTime = 0;
const float MaxRPM = 100.0;
const float MaxPWM = 255.0;
const int Number_of_positions = 10;

float offsetMotor1 = 0.0;
float offsetMotor2 = 0.0;
float offsetMotor3 = 0.0;

// #############################################################################################################################
// target positions for each motor which updates after a time interval
// #############################################################################################################################

// float Target_positions[6][3] = {
//     {0.0, 0.0, 0.0},         // Position 1 (A)
//     {0.0, -180.0, 180.0},    // Position 2 (B)
//     {90.0, -180.0, 90.0},    // Position 3 (C)
//     {180.0, -180.0, 0.0},    // Position 4 (D)
//     {270.0, -180.0, -90.0},  // Position 5 (X)
//     {0.0, -180.0 ,180.0},
// };

int Target_position_Index = 0;  // Keeps track of the current position

// // Define the fixed positions for motor 1 and 3
// float Target_positions[6][3] = {
//     {0.0, 0.0, 0.0},       // Position 1 (A)
//     {90.0, 0.0, -90.0},    // Position 2 (B)
//     {180.0, 0.0, -180.0},  // Position 3 (C)
//     {270.0, 0.0, -270.0},  // Position 4 (D)
//     {-90.0, 0.0, 90.0},   // Position 5 (X)
//     {-180.0, 0.0 ,180.0},
// };

// // Define the fixed positions for motor 2 and 3
// float Target_positions[6][3] = {
//     {0.0, 0.0, 0.0},       // Position 1 (A)
//     {0.0, 90.0, -90.0},    // Position 2 (B)
//     {0.0, 180.0, -180.0},  // Position 3 (C)
//     {0.0, 270.0, -270.0},  // Position 4 (D)
//     {0.0, -90.0, 90.0},   // Position 5 (X)
//     {0.0, -180.0 ,180.0},
// };


// // Define the fixed positions for motor 1 and 2
// float Target_positions[6][3] = {
//     {0.0, 0.0, 0.0},       // Position 1 (A)
//     {90.0, -90.0, 0.0},    // Position 2 (B)
//     {180.0, -180.0, 0.0},  // Position 3 (C)
//     {270.0, -270.0, 0.0},  // Position 4 (D)
//     {-90.0, 90.0, 0.0},   // Position 5 (X)
//     {-180.0, 180.0 ,0.0},
// };

// // Define the fixed positions for motor 1 
// float Target_positions[6][3] = {
//     {0.0, 0.0, 0.0},       // Position 1 (A)
//     {90.0, 0.0, 0.0},    // Position 2 (B)
//     {180.0, 0.0, 0.0},  // Position 3 (C)
//     {270.0, 0.0, 0.0},  // Position 4 (D)
//     {-90.0, 0.0, 0.0},   // Position 5 (X)
//     {-180.0, 0.0 ,0.0},
// };

// // Define the fixed positions for motor 2
// float Target_positions[6][3] = {
//     {0.0, 0.0, 0.0},       // Position 1 (A)
//     {0.0, -90.0, 0.0},    // Position 2 (B)
//     {0.0, -180.0, 0.0},  // Position 3 (C)
//     {0.0, -270.0, 0.0},  // Position 4 (D)
//     {0.0, 90.0, 0.0},   // Position 5 (X)
//     {0.0, 180.0 ,0.0},
// };

// // Define the fixed positions for motor 3
// float Target_positions[6][3] = {
//     {0.0, 0.0, 0.0},       // Position 1 (A)
//     {0.0, 0.0, -90.0},    // Position 2 (B)
//     {0.0, 0.0, -180.0},  // Position 3 (C)
//     {0.0, 0.0, -270.0},  // Position 4 (D)
//     {0.0, 0.0, 90.0},   // Position 5 (X)
//     {0.0, 0.0 ,180.0},
// };


float Target_positions[10][3] = {
    {0.0, 0.0, 0.0},         // Position 1 (A)
    {0.0, -180.0, 180.0},    // Position 2 (B)
    {90.0, -180.0, 90.0},    // Position 3 (C)
    {180.0, -180.0, 0.0},    // Position 4 (D)
    {270.0, -180.0, -90.0},  // Position 5 (X)
    {360.0, -180.0, -180.0},
    {270.0, -180.0, -90.0},
    {180.0, -180.0, 0.0}, 
    {90.0, -180.0, 90.0},
    {0.0, -180.0 ,180.0},
};

// #############################################################################################################################
// Motor structure
// #############################################################################################################################

struct Motor {
  long encoderValue;
  float currentPosition;
  float lastPostion;
  float targetPosition;
  float error;
  float prevError;
  float position_error;
  float integral;
  float derivative;
  float pwm;
  long lastTime;
  float rpm;
  //float offsetMotor;

  Motor() : encoderValue(0), currentPosition(0.0), lastPostion(0.0), targetPosition(0.0), error(0.0), prevError(0.0), position_error(0.0), integral(0.0), derivative(0.0), pwm(0.0), lastTime(0), rpm(0.0) {}
};

// #############################################################################################################################
// multiple instances of motor structure for each motor 
// #############################################################################################################################
Motor motor1;
Motor motor2;
Motor motor3;

// #############################################################################################################################
// SPI settings 
// #############################################################################################################################

// Define Chip Select (CS) pins for each LS7366R counter
const int CS_PIN_1 = 21;  // Counter 1
const int CS_PIN_2 = 22;  // Counter 2
const int CS_PIN_3 = 23;  // Counter 3

// Define SPI clock speed (adjust based on your requirements)
const uint32_t SPI_CLOCK = 15000000;  

// Define commands for LS7366R
const byte CLEAR_COUNTER = 0x20;  // Command to clear counter
const byte READ_COUNTER = 0x60;   // Command to read counter
const byte WRITE_MDR0 = 0x88;     // Command to write to MDR0 register
const byte WRITE_MDR1 = 0x90;     // Command to write to MDR1 register

// Define SPI settings (Clock speed, MSB first, SPI mode 0)
SPISettings spiSettings(SPI_CLOCK, MSBFIRST, SPI_MODE0);


// #############################################################################################################################
// function definations
// #############################################################################################################################

void CalculateRPM(Motor& motor, float deltaTime)
{
  motor.rpm = motor.position_error * (60000.0 / deltaTime);
}

// Define a function to calculate the PID output
float calculatePID(Motor& motor, float finalPosition, float currentTime) 
{
  motor.error = finalPosition - motor.currentPosition;
  float dt = currentTime - motor.lastTime;
  motor.position_error = motor.currentPosition - motor.lastPostion;
  CalculateRPM(motor, dt);
  motor.integral += motor.error * (dt) / 1000.0;
  motor.derivative = (motor.error - motor.prevError) / (dt);
  motor.pwm = PID_KP * motor.error + PID_KI * motor.integral + PID_KD * motor.derivative;
  motor.prevError = motor.error;
  motor.lastTime = currentTime;
  return motor.pwm;
}

// Define a function to run a motor
void runMotor(Motor& motor, int dirPin, int pwmPin) 
{
  if (motor.pwm > 0) 
  {
    digitalWrite(dirPin, LOW); // Clockwise rotation
  } else 
  {
    digitalWrite(dirPin, HIGH); // Counter-clockwise rotation
  }
  motor.pwm = abs(motor.pwm);
  motor.pwm = constrain(motor.pwm, PWM_MIN, PWM_MAX);
  analogWrite(pwmPin, motor.pwm);
}

// Define a function to update the motor positions
void updateMotorPositions(Motor& motor1, Motor& motor2, Motor& motor3) 
{
  motor1.currentPosition = (motor1.encoderValue * 360.0) / (LINES_PER_REVOLUTION * MOTOR_GEAR_RATIO * RING_GEAR_RATIO);
  motor2.currentPosition = (motor2.encoderValue * 360.0) / (LINES_PER_REVOLUTION * MOTOR_GEAR_RATIO * RING_GEAR_RATIO);
  motor3.currentPosition = (motor3.encoderValue * 360.0) / (LINES_PER_REVOLUTION * MOTOR_GEAR_RATIO * RING_GEAR_RATIO);
}

// Function to initialize a counter (set MDR0 and MDR1)
void initCounter(int csPin) 
{
  // Select the counter by pulling the CS pin low
  digitalWrite(csPin, LOW);

  // Begin SPI transaction with the desired settings
  SPI.beginTransaction(spiSettings);

  // Write to MDR0 (configure quadrature mode, etc.)
  SPI.transfer(WRITE_MDR0);  // Command to write MDR0
  SPI.transfer(0x03);        // Configure for 4x quadrature mode

  // Write to MDR1 (set counter to 32-bit mode)
  SPI.transfer(WRITE_MDR1);  // Command to write MDR1
  SPI.transfer(0x00);        // 32-bit counter, free-running mode

  // Clear the counter to start from 0
  SPI.transfer(CLEAR_COUNTER);  // Clear the counter

  // End the SPI transaction
  SPI.endTransaction();

  // Deselect the counter by pulling the CS pin high
  digitalWrite(csPin, HIGH);
}

// Function to read the current value of the counter
long readCounter(int csPin) 
{
  long counterValue = 0;

  // Select the counter by pulling the CS pin low
  digitalWrite(csPin, LOW);

  // Begin SPI transaction with the desired settings
  SPI.beginTransaction(spiSettings);

  // Send the read counter command
  SPI.transfer(READ_COUNTER);

  // Read 4 bytes of the counter value (32-bit value)
  for (int i = 0; i < 4; i++) {
    counterValue = (counterValue << 8) | SPI.transfer(0x00);
  }

  // End the SPI transaction
  SPI.endTransaction();

  // Deselect the counter by pulling the CS pin high
  digitalWrite(csPin, HIGH);

  return counterValue;
}

// #############################################################################################################################
// Main program
// #############################################################################################################################

void setup()
{
    // Initialize serial communication for debugging
  Serial.begin(115200);
  
  // Initialize SPI communication
  SPI.begin();
  
  // Initialize Chip Select pins for each counter
  pinMode(CS_PIN_1, OUTPUT);
  pinMode(CS_PIN_2, OUTPUT);
  pinMode(CS_PIN_3, OUTPUT);
  
  // Deselect all counters initially
  digitalWrite(CS_PIN_1, HIGH);
  digitalWrite(CS_PIN_2, HIGH);
  digitalWrite(CS_PIN_3, HIGH);

  // Initialize all counters with the desired configuration
  initCounter(CS_PIN_1);
  initCounter(CS_PIN_2);
  initCounter(CS_PIN_3);

  pinMode(pwmPin1, OUTPUT);
  pinMode(dirPin1, OUTPUT);
  pinMode(pwmPin2, OUTPUT);
  pinMode(dirPin2, OUTPUT);
  pinMode(pwmPin3, OUTPUT);
  pinMode(dirPin3, OUTPUT);

  runMotor(motor1, dirPin1, pwmPin1);
  runMotor(motor2, dirPin2, pwmPin2);
  runMotor(motor3, dirPin3, pwmPin3);
}

void loop()
{
  currentTime = millis();  // used to keep track of time passed to update the target position.

  motor1.encoderValue = readCounter(CS_PIN_1); 
  long currentTime1 = millis();
  motor2.encoderValue = readCounter(CS_PIN_2);
  long currentTime2 = millis();
  motor3.encoderValue = readCounter(CS_PIN_3);
  long currentTime3 = millis();

  updateMotorPositions(motor1, motor2, motor3);

  // Calculate PID outputs for each motor
  motor1.pwm = calculatePID(motor1, Target_positions[Target_position_Index][0], currentTime1);
  motor2.pwm = calculatePID(motor2, Target_positions[Target_position_Index][1], currentTime2);
  motor3.pwm = calculatePID(motor3, Target_positions[Target_position_Index][2], currentTime3);

  // Run the motors
  runMotor(motor1, dirPin1, pwmPin1);
  runMotor(motor2, dirPin2, pwmPin2);
  runMotor(motor3, dirPin3, pwmPin3);

    // Check if 10 seconds have passed
  if (currentTime - lastUpdateTime >= UPDATE_INTERVAL) 
  {
    Target_position_Index++;
    if (Target_position_Index >= Number_of_positions) 
    {
      Target_position_Index = 0; // Loop back to the first position set
    }
    lastUpdateTime = currentTime; // Reset the last update time
  }

    // Print debug information
  Serial.print(">Current Position 1: ");
  Serial.println(motor1.currentPosition);

  Serial.print(">Current Position 2: ");
  Serial.println(motor2.currentPosition);

  Serial.print(">Current Position 3: ");
  Serial.println(motor3.currentPosition);

  Serial.print(">PWM 1: ");
  Serial.println(motor1.pwm);

  Serial.print(">PWM 2: ");
  Serial.println(motor2.pwm);

  Serial.print(">PWM 3: ");
  Serial.println(motor3.pwm);

  // Serial.print(">RPM of motor 1:");
  // Serial.println(motor1.rpm);

  // Serial.print(">RPM of motor 2:");
  // Serial.println(motor2.rpm);

  // Serial.print(">RPM of motor 3:");
  // Serial.println(motor3.rpm);

  Serial.print(">Target index:");
  Serial.println(Target_position_Index);

  delay(10);
}