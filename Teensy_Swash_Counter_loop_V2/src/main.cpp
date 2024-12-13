#include <Arduino.h>
#include <SPI.h>
#include <EEPROM.h>

// #############################################################################################################################
// Pin definations for drivers 
// #############################################################################################################################

const int pwmPin1 = 9;  // ( driver 1  pwm pin = 5, dir pin = 4)
const int dirPin1 = 10;

const int pwmPin2 = 8;  // (driver 2 pwm pin = 6, dir pin = 7)
const int dirPin2 = 7;

const int pwmPin3 = 5;  // (driver 3 pwm pin = 9, dir pin = 8)
const int dirPin3 = 6;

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
  float lastDerivative;
  float deltaP;
  float max_pwm_Clockwise;
  float max_pwm_CounterClockwise;
  float max_pwm;
  bool direction;

  Motor() : encoderValue(0), currentPosition(0.0), lastPostion(0.0), targetPosition(0.0), error(0.0), prevError(0.0), position_error(0.0), integral(0.0), 
            derivative(0.0), pwm(0.0), lastTime(0), rpm(0.0), lastDerivative(0.0), deltaP(0.0), max_pwm_Clockwise(0), max_pwm_CounterClockwise(0), 
            max_pwm(0.0), direction(LOW) {}
};

// #############################################################################################################################
// Define constants
// #############################################################################################################################

const int UPDATE_INTERVAL = 3000; // 5 seconds
const float LINES_PER_REVOLUTION = 52.0;  //  do not change
const float MOTOR_GEAR_RATIO = 174;       //  do not change
const float RING_GEAR_RATIO = 4;          //  do not change

// const float PID_KP1 = 16.0;
// const float PID_KI1 = 0.00;
// const float PID_KD1 = 1.5;

// const float PID_KP2 = 16.0;
// const float PID_KI2 = 0.00;
// const float PID_KD2 =  1.5;

// const float PID_KP3 = 16.0;
// const float PID_KI3 = 0.00;
// const float PID_KD3 = 1.5;

float PID_KP1 = 17.5;
const float PID_KI1 = 0.00;
const float PID_KD1 = 1.5;

float PID_KP2 = 16.0;
const float PID_KI2 = 0.00;
const float PID_KD2 =  1.5;

const float PID_KP3 = 17.0;
const float PID_KI3 = 0.00;
const float PID_KD3 = 1.5;

const float PWM_MIN = 0.0;
const float PWM_MAX = 200; 

unsigned long  currentTime = 0;   // stores the current time while the loop() is running 
unsigned long lastUpdateTime = 0; // stores when the target position was updated 

int Target_position_Index = 0;  // Keeps track of the current position

const long PositonRange = 100000; // this variable is used as a threshold to remove noise 

long counterValue = 0; // variable that counts encoder values 
const float Deg_per_sec_to_rpm = 6.0; // this factor is used to convert from degrees per second to rpm

//const float factor_for_rpm = 3.0;

float motor_1_target = 0.0;
float motor_2_target = 0.0;
float motor_3_target = 0.0;

String last_user_input = "x";

bool intermediateStepActive = false;
String finalTarget = "";  // to hold the final target position after intermediate

unsigned long intermediateStepTime = 0; // Time when the intermediate step was set
const unsigned long intermediateStepDuration = 1000; // 1 second for intermediate step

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

float Target_positions[5][3] = {
    {0.0, 0.0, 0.0},         // Position 1 (X)
    {0.0, -180.0, 180.0},    // Position 2 (A)
    {90.0, -180.0, 90.0},    // Position 3 (B)
    {180.0, -180.0, 0.0},    // Position 4 (C)
    {270.0, -180.0, -90.0},  // Position 5 (D)
};

// // Define the fixed positions for motor 1 and 3
// float Target_positions[6][3] = {
//     {0.0, -180.0, 0.0},       
//     {90.0, -180.0, -90.0},    
//     {180.0,-180.0, -180.0}, 
//     {270.0,-180.0, -270.0},  
//     {180.0, -180.0, -180.0},
//     {90.0, -180.0, -90.0},   
// };

// // Define the fixed positions for motor 2 and 3
// float Target_positions[6][3] = {
//     {0.0, 0.0, 0.0},       // Position 1 (A)
//     {0.0, 90.0, -90.0},    // Position 2 (B)
//     {0.0, 180.0, -180.0},  // Position 3 (C)
//     {0.0, 270.0, -270.0},  // Position 4 (D)
//     {0.0, 180.0, -180.0},
//     {0.0, 90.0, -90.0}, 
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

int Number_of_positions = sizeof(Target_positions) / sizeof(Target_positions[0]);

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
  motor.rpm = (motor.position_error *1000) / (Deg_per_sec_to_rpm * deltaTime);
}

// Define a function to calculate the PID output
float calculatePID(Motor& motor, float finalPosition, float currentTime, float PID_KP, float PID_KI, float PID_KD) 
{
  motor.error = finalPosition - motor.currentPosition;
  float dt = currentTime - motor.lastTime;
  motor.position_error = motor.currentPosition - motor.lastPostion;
  CalculateRPM(motor, dt);
  motor.integral += motor.error * (dt) / 1000.0;
  motor.derivative = (motor.error - motor.prevError) / (dt);
  // if (motor.derivative>6)
  // {
  //   motor.derivative = motor.lastDerivative;
  // }
  motor.pwm = PID_KP * motor.error + PID_KI * motor.integral + PID_KD * motor.derivative;
  motor.prevError = motor.error;
  motor.lastTime = currentTime;
  motor.lastDerivative = motor.derivative;
  motor.lastPostion = motor.currentPosition;
  return motor.pwm;
}

// Define a function to run a motor
void runMotor(Motor& motor, int dirPin, int pwmPin) 
{
  //float maxpwm = 0;
  if (motor.pwm > 0) 
  {
    motor.direction = LOW;
    digitalWrite(dirPin, motor.direction); // motor is Counter-clockwise swash is clockwise
    //maxpwm = motor.max_pwm_Clockwise;
  } 
  else 
  {
    motor.direction = HIGH;
    digitalWrite(dirPin, motor.direction); //motor is clockwise and swash is Counter-clockwise rotation
    //maxpwm = motor.max_pwm_CounterClockwise;
  }
  motor.pwm = abs(motor.pwm);
  motor.pwm = constrain(motor.pwm, PWM_MIN, motor.max_pwm);
  // float rpm_error = motor3.rpm - motor.rpm;
  // float new_pwm = motor.pwm + (rpm_error * factor_for_rpm);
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
long readCounter(int csPin, Motor& motor) 
{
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

  long timeStamp = millis();
  float counterValue_deg = (counterValue * 360.0) / (LINES_PER_REVOLUTION * MOTOR_GEAR_RATIO * RING_GEAR_RATIO);
  motor.deltaP = abs(counterValue_deg - motor.currentPosition)/ (timeStamp-motor.lastTime);
  if (motor.deltaP>1.0)
  {
    counterValue = motor.encoderValue;
  }

  // End the SPI transaction
  SPI.endTransaction();

  // Deselect the counter by pulling the CS pin high
  digitalWrite(csPin, HIGH);

  return counterValue;
}

void readAndUpdateMotorPositions() {
    motor1.encoderValue = readCounter(CS_PIN_1, motor1);
    motor2.encoderValue = readCounter(CS_PIN_2, motor2);
    motor3.encoderValue = readCounter(CS_PIN_3, motor3);
    updateMotorPositions(motor1, motor2, motor3);
}

void applyPIDControl() {
    // Calculate PID outputs for each motor
    motor1.pwm = calculatePID(motor1, motor_1_target, millis(), PID_KP1, PID_KI1, PID_KD1);
    motor2.pwm = calculatePID(motor2, motor_2_target, millis(), PID_KP2, PID_KI2, PID_KD2);
    motor3.pwm = calculatePID(motor3, motor_3_target, millis(), PID_KP3, PID_KI3, PID_KD3);

    // Run the motors
    runMotor(motor1, dirPin1, pwmPin1);
    runMotor(motor2, dirPin2, pwmPin2);
    runMotor(motor3, dirPin3, pwmPin3);
}

// this will update the intermidiate position by checking position error
// void updateTargetPosition(String userInput) {
//     if (!intermediateStepActive && ((last_user_input == "b" && userInput == "x") || (last_user_input == "x" && userInput == "b"))) 
//     {
//       // Set target to intermediate step first
//       motor_1_target = Target_positions[1][0];  // 'a' as the intermediate
//       motor_2_target = Target_positions[1][1];
//       motor_3_target = Target_positions[1][2];
//       finalTarget = userInput;  // Set the final target to be transitioned after intermediate
//       intermediateStepActive = true;  // Flag that an intermediate step is active
//     } 
//     else if (!intermediateStepActive && ((last_user_input == "d" && userInput == "x") || (last_user_input == "x" && userInput == "d")))
//     {
//       // Set target to intermediate step first
//       motor_1_target = Target_positions[3][0];  // 'a' as the intermediate
//       motor_2_target = Target_positions[3][1];
//       motor_3_target = Target_positions[3][2];
//       finalTarget = userInput;  // Set the final target to be transitioned after intermediate
//       intermediateStepActive = true;  // Flag that an intermediate step is active
//     }
//     else 
//     {
//       // Direct or final transition to the target
//       int index = userInput == "x" ? 0 :
//                   userInput == "a" ? 1 :
//                   userInput == "b" ? 2 :
//                   userInput == "c" ? 3 : 4;
//       motor_1_target = Target_positions[index][0];
//       motor_2_target = Target_positions[index][1];
//       motor_3_target = Target_positions[index][2];
//       intermediateStepActive = false;  // No intermediate step active
//       finalTarget = "";  // Clear the final target as we are directly setting it
//     }
//     last_user_input = userInput;  // Update last input to the new user input
// }

// this will update the intermidiate and final target time based
void updateTargetPosition(String userInput) {
    unsigned long currentTime = millis();
    
    if (intermediateStepActive) {
        // Check if enough time has passed since the intermediate step was set
        if (currentTime - intermediateStepTime >= intermediateStepDuration) {
            // Transition to the final target after the intermediate step
            int index = finalTarget == "x" ? 0 :
                        finalTarget == "a" ? 1 :
                        finalTarget == "b" ? 2 :
                        finalTarget == "c" ? 3 : 4;
            motor_1_target = Target_positions[index][0];
            motor_2_target = Target_positions[index][1];
            motor_3_target = Target_positions[index][2];
            intermediateStepActive = false; // Reset the flag
            finalTarget = ""; // Clear the final target
        }
    } else {
        // Determine the intermediate step based on the transition
        if ((last_user_input == "x" && (userInput == "b" || userInput == "d")) ||
            (userInput == "x" && (last_user_input == "b" || last_user_input == "d"))) {
            intermediateStepActive = true; // Set the intermediate step flag
            intermediateStepTime = currentTime; // Record the time the intermediate step was set
            if (userInput == "b" || last_user_input == "b") {
                // Use 'a' as intermediate for transitions involving 'b'
                motor_1_target = Target_positions[1][0];
                motor_2_target = Target_positions[1][1];
                motor_3_target = Target_positions[1][2];
                finalTarget = userInput; // Set 'b' as the final target
            } else {
                // Use 'c' as intermediate for transitions involving 'd'
                motor_1_target = Target_positions[3][0];
                motor_2_target = Target_positions[3][1];
                motor_3_target = Target_positions[3][2];
                finalTarget = userInput; // Set 'd' as the final target
            }
        } else {
            // Direct transition for other cases
            int index = userInput == "x" ? 0 :
                        userInput == "a" ? 1 :
                        userInput == "b" ? 2 :
                        userInput == "c" ? 3 : 4;
            motor_1_target = Target_positions[index][0];
            motor_2_target = Target_positions[index][1];
            motor_3_target = Target_positions[index][2];
            intermediateStepActive = false; // No intermediate step active
            finalTarget = ""; // Clear the final target
        }
    }
    last_user_input = userInput; // Update last input to the new user input
}

void define_max_pwm()
{
    // this section defines different max pwm values for each motor at different positions 
  // if (motor1.rpm != 0.0)
  // {
  //   if (motor1.lastPostion>=0.0 && motor1.lastPostion <= 90.0 && motor1.direction == LOW)
  //   {
  //     PID_KP1 = 25.0;
  //     motor1.max_pwm = 220;
  //     motor3.max_pwm = 200;      
  //   }
  //   else if (motor1.lastPostion>=90.0 && motor1.lastPostion <= 180.0 && motor1.direction == LOW)
  //   {
  //     PID_KP1 = 17.0;
  //     motor1.max_pwm = 228;
  //     motor3.max_pwm = 200;
  //   }
  //   else if (motor1.lastPostion>=180.0 && motor1.lastPostion <= 270.0 && motor1.direction == LOW)
  //   {
  //     PID_KP1 = 16.0;
  //     motor1.max_pwm = 190;
  //     motor3.max_pwm = 200;
  //   }
  //   else if (motor1.lastPostion>=270.0 && motor1.lastPostion <= 360.0 && motor1.direction == LOW)
  //   {
  //     PID_KP1 = 16.0;
  //     motor1.max_pwm = 190;
  //     motor3.max_pwm = 200;
  //   }
  //   else if (motor1.lastPostion>=0.0 && motor1.lastPostion <= 90.0 && motor1.direction == HIGH)
  //   {
  //     PID_KP1 = 17.0;
  //     motor1.max_pwm = 174;
  //     motor3.max_pwm = 200;     
  //   }
  //   else if (motor1.lastPostion>=90.0 && motor1.lastPostion <= 180.0 && motor1.direction == HIGH)
  //   {
  //     PID_KP1 = 16.0;
  //     motor1.max_pwm = 174;
  //     motor3.max_pwm = 200;
  //   }
  //   else if (motor1.lastPostion>=180.0 && motor1.lastPostion <= 270.0 && motor1.direction == HIGH)
  //   {
  //     PID_KP1 = 17.0;
  //     motor1.max_pwm = 210;
  //     motor3.max_pwm = 200;
  //   }
  //   else if (motor1.lastPostion>=270.0 && motor1.lastPostion <= 360.0 && motor1.direction == HIGH)
  //   {
  //     PID_KP1 = 26.0;
  //     motor1.max_pwm = 197;
  //     motor3.max_pwm = 200;
  //   }
  //   else
  //   {
  //     PID_KP1 = 17.0;
  //     motor1.max_pwm = 200;
  //     motor2.max_pwm = 200;
  //     motor3.max_pwm = 200;
  //   }
  // }

  // else if(motor2.rpm !=0)
  // {
  //   if (motor2.lastPostion<=0.0 && motor2.lastPostion >=-180.0 && motor2.direction == HIGH)
  //   {
  //     motor2.max_pwm = 180;
  //     motor3.max_pwm = 200;
  //   }
  //   else if (motor2.lastPostion<=0.0 && motor2.lastPostion >=-180.0 && motor2.direction == LOW)
  //   {
  //     motor2.max_pwm = 213;
  //     motor3.max_pwm = 200;
  //   }
  //   else
  //   {
  //     PID_KP1 = 17.0;
  //     motor1.max_pwm = 200;
  //     motor2.max_pwm = 200;
  //     motor3.max_pwm = 200;
  //   }
  // }

  // else
  // {
  //   PID_KP1 = 17.0;
  //   motor1.max_pwm = 200;
  //   motor2.max_pwm = 200;
  //   motor3.max_pwm = 200;
  // }

    if (motor1.rpm != 0.0)
  {
    if (motor1.lastPostion>=0.0 && motor1.lastPostion <= 90.0 && motor1.direction == LOW)
    {
      PID_KP1 = 25.0;
      motor1.max_pwm = 228;
      motor3.max_pwm = 200;      
    }
    else if (motor1.lastPostion>=90.0 && motor1.lastPostion <= 180.0 && motor1.direction == LOW)
    {
      PID_KP1 = 17.0;
      motor1.max_pwm = 235;
      motor3.max_pwm = 200;
    }
    else if (motor1.lastPostion>=180.0 && motor1.lastPostion <= 270.0 && motor1.direction == LOW)
    {
      PID_KP1 = 15.0;
      motor1.max_pwm = 190;
      motor3.max_pwm = 200;
    }
    else if (motor1.lastPostion>=270.0 && motor1.lastPostion <= 360.0 && motor1.direction == LOW)
    {
      PID_KP1 = 16.0;
      motor1.max_pwm = 182;
      motor3.max_pwm = 200;
    }
    else if (motor1.lastPostion>=0.0 && motor1.lastPostion <= 90.0 && motor1.direction == HIGH)
    {
      PID_KP1 = 17.0;
      motor1.max_pwm = 170;
      motor3.max_pwm = 200;     
    }
    else if (motor1.lastPostion>=90.0 && motor1.lastPostion <= 180.0 && motor1.direction == HIGH)
    {
      PID_KP1 = 16.0;
      motor1.max_pwm = 174;
      motor3.max_pwm = 200;
    }
    else if (motor1.lastPostion>=180.0 && motor1.lastPostion <= 270.0 && motor1.direction == HIGH)
    {
      PID_KP1 = 17.0;
      motor1.max_pwm = 220;
      motor3.max_pwm = 200;
    }
    else if (motor1.lastPostion>=270.0 && motor1.lastPostion <= 360.0 && motor1.direction == HIGH)
    {
      PID_KP1 = 26.0;
      motor1.max_pwm = 200;
      motor3.max_pwm = 200;
    }
    else
    {
      PID_KP1 = 17.0;
      motor1.max_pwm = 200;
      motor2.max_pwm = 200;
      motor3.max_pwm = 200;
    }
  }

  else if(motor2.rpm !=0)
  {
    if (motor2.lastPostion<=0.0 && motor2.lastPostion >=-180.0 && motor2.direction == HIGH)
    {
      PID_KP2 = 20.0;
      motor2.max_pwm = 195;
      motor3.max_pwm = 200;
    }
    else if (motor2.lastPostion<=0.0 && motor2.lastPostion >=-180.0 && motor2.direction == LOW)
    {
      motor2.max_pwm = 225;
      motor3.max_pwm = 200;
    }
    else
    {
      PID_KP1 = 17.0;
      motor1.max_pwm = 200;
      motor2.max_pwm = 200;
      motor3.max_pwm = 200;
    }
  }

  else
  {
    PID_KP1 = 17.0;
    motor1.max_pwm = 200;
    motor2.max_pwm = 200;
    motor3.max_pwm = 200;
  }
}

void Print_values()
{
  // Print debug information
  Serial.print(">motor 1: ");
  Serial.println(motor1.currentPosition);

  Serial.print(">motor 2: ");
  Serial.println(motor2.currentPosition);

  Serial.print(">motor 3: ");
  Serial.println(motor3.currentPosition);

  Serial.print(">PWM 1: ");
  Serial.println(motor1.pwm);

  Serial.print(">PWM 2: ");
  Serial.println(motor2.pwm);

  Serial.print(">PWM 3: ");
  Serial.println(motor3.pwm);

  Serial.print(">RPM of motor 1:");
  Serial.println(motor1.rpm);

  Serial.print(">RPM of motor 2:");
  Serial.println(motor2.rpm);

  Serial.print(">RPM of motor 3:");
  Serial.println(motor3.rpm);

  // Serial.print(">Target index:");
  // Serial.println(Target_position_Index);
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

// void loop()
// {
//   motor1.max_pwm = 200;
//   motor2.max_pwm = 200;
//   motor3.max_pwm = 200;
  
//   define_max_pwm();

//   currentTime = millis(); // used to keep track of time passed to update the target position.

//   // reads the individual counter values and
//   motor1.encoderValue = readCounter(CS_PIN_1, motor1);
//   long currentTime1 = millis();
//   motor2.encoderValue = readCounter(CS_PIN_2, motor2);
//   long currentTime2 = millis();
//   motor3.encoderValue = readCounter(CS_PIN_3, motor3);
//   long currentTime3 = millis();

//   updateMotorPositions(motor1, motor2, motor3);

//   // Calculate PID outputs for each motor
//   motor1.pwm = calculatePID(motor1, motor_1_target, currentTime1, PID_KP1, PID_KI1, PID_KD1);
//   motor2.pwm = calculatePID(motor2, motor_2_target, currentTime2, PID_KP2, PID_KI2, PID_KD2);
//   motor3.pwm = calculatePID(motor3, motor_3_target, currentTime3, PID_KP3, PID_KI3, PID_KD3);

//   // Run the motors
//   runMotor(motor1, dirPin1, pwmPin1);
//   runMotor(motor2, dirPin2, pwmPin2);
//   runMotor(motor3, dirPin3, pwmPin3);

//   // Check if interval has passed
//   if (currentTime - lastUpdateTime >= UPDATE_INTERVAL)
//   {
//     Print_values();

//     Serial.println("Enter the target position");
//     // if(Serial.available())
//     // {
//     //   char UserInput = Serial.read();
//     //   if(UserInput == 'x')
//     //   {
//     //     motor_1_target = Target_positions[0][0];
//     //     motor_2_target = Target_positions[0][1];
//     //     motor_3_target = Target_positions[0][2];
//     //   }
//     //   else if(UserInput == 'a')
//     //   {
//     //     motor_1_target = Target_positions[1][0];
//     //     motor_2_target = Target_positions[1][1];
//     //     motor_3_target = Target_positions[1][2];
//     //   }
//     //   else if(UserInput == 'b')
//     //   {
//     //     motor_1_target = Target_positions[2][0];
//     //     motor_2_target = Target_positions[2][1];
//     //     motor_3_target = Target_positions[2][2];
//     //   }
//     //   else if(UserInput == 'c')
//     //   {
//     //     motor_1_target = Target_positions[3][0];
//     //     motor_2_target = Target_positions[3][1];
//     //     motor_3_target = Target_positions[3][2];
//     //   }
//     //   else if(UserInput == 'd')
//     //   {
//     //     motor_1_target = Target_positions[4][0];
//     //     motor_2_target = Target_positions[4][1];
//     //     motor_3_target = Target_positions[4][2];
//     //   }
//     //   lastUpdateTime = currentTime; // Reset the last update time
//     //   last_user_input = UserInput; // store the last user input 
//     // }

//     if(Serial.available())
//     {
//       String UserInput = Serial.readStringUntil('\n');
//       UserInput.trim();
//       Serial.print("Recieved input: ");
//       Serial.println(UserInput);
//       if(UserInput == "x")
//       {
//         if(last_user_input == "b")
//         {
//           motor_1_target = Target_positions[0][0];
//           motor_2_target = Target_positions[0][1];
//           motor_3_target = Target_positions[0][2];
//           // add a pwm or pid logic
//         }
//         else if(last_user_input == "d")
//         {
//           motor_1_target = Target_positions[0][0];
//           motor_2_target = Target_positions[0][1];
//           motor_3_target = Target_positions[0][2];
//           // add a pwm or pid logic
//         }
//         else
//         {
//           motor_1_target = Target_positions[0][0];
//           motor_2_target = Target_positions[0][1];
//           motor_3_target = Target_positions[0][2];
//         }
//       }
//       else if(UserInput == "a")
//       {
//           motor_1_target = Target_positions[1][0];
//           motor_2_target = Target_positions[1][1];
//           motor_3_target = Target_positions[1][2];
//       }
//       else if(UserInput == "b")
//       {
//         if(last_user_input == "x")
//         {
//           motor_1_target = Target_positions[2][0];
//           motor_2_target = Target_positions[2][1];
//           motor_3_target = Target_positions[2][2];
//           // add a pwm logic
//         }
//         else 
//         {
//           motor_1_target = Target_positions[2][0];
//           motor_2_target = Target_positions[2][1];
//           motor_3_target = Target_positions[2][2];
//         }
//       }
//       else if(UserInput == "c")
//       {
//         motor_1_target = Target_positions[3][0];
//         motor_2_target = Target_positions[3][1];
//         motor_3_target = Target_positions[3][2];
//       }
//       else if(UserInput == "d")
//       {
//         if(last_user_input == "x")
//         {
//           motor_1_target = Target_positions[4][0];
//           motor_2_target = Target_positions[4][1];
//           motor_3_target = Target_positions[4][2];
//           // add a pwm or pid logic
//         }
//         else 
//         {
//           motor_1_target = Target_positions[4][0];
//           motor_2_target = Target_positions[4][1];
//           motor_3_target = Target_positions[4][2];
//         }
//       }
//       last_user_input = UserInput;
//       lastUpdateTime = currentTime;
//     }
//     // lastUpdateTime = currentTime;
//   }

//   Print_values(); 

//   delay(20);
// }

void loop() {
    currentTime = millis(); // Get the current time

    define_max_pwm();

    readAndUpdateMotorPositions();

    // Check if interval has passed or intermediate step is completed
    if (intermediateStepActive && abs(motor_1_target - motor1.currentPosition) < 1 && 
        abs(motor_2_target - motor2.currentPosition) < 1 &&
        abs(motor_3_target - motor3.currentPosition) < 1) {
        // If motors have reached the intermediate target, move to the final target
        updateTargetPosition(finalTarget);  // This will set the motors to the final target
    }
    
    if (currentTime - lastUpdateTime >= UPDATE_INTERVAL) {
        Serial.println("Enter the target position");
        if (Serial.available()) {
            String UserInput = Serial.readStringUntil('\n');
            UserInput.trim();
            Serial.print("Received input: ");
            Serial.println(UserInput);
            updateTargetPosition(UserInput);
            lastUpdateTime = currentTime;
        }
    }

    applyPIDControl();
    Print_values();
    delay(20);
}
