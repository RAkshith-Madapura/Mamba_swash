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

  Motor() : encoderValue(0), currentPosition(0.0), lastPostion(0.0), targetPosition(0.0), error(0.0), prevError(0.0), position_error(0.0), integral(0.0), derivative(0.0), pwm(0.0), lastTime(0), rpm(0.0), lastDerivative(0.0), deltaP(0.0), max_pwm_Clockwise(0), max_pwm_CounterClockwise(0), max_pwm(0.0), direction(LOW) {}
};

// #############################################################################################################################
// Define constants
// #############################################################################################################################

const int UPDATE_INTERVAL = 5000; // 5 seconds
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

const float factor_for_rpm = 3.0;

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

// float Target_positions[10][3] = {
//     {0.0,      0.0,   0.0},         // Position 1 (A)
//     {0.0,   -180.0, 180.0},    // Position 2 (B)
//     {135.0, -180.0,  45.0},    // Position 3 (C)
//     {150.0, -180.0,  30.0},    // Position 4 (D)
//     {180.0, -180.0,   0.0},  // Position 5 (X)
//     {210,  -180.0,  -30.0},
//     {270.0, -180.0, -90.0},
//     {180.0, -180.0, 0.0}, 
//     {90.0, -180.0, 90.0},
//     {0.0, -180.0 ,180.0},
// };

// // Define the fixed positions for motor 2 and 3
// float Target_positions[4][3] = {
//     {0.0, 0.0, 0.0},   
//     {0.0, 180.0, -180.0},   
//     {0.0, 0.0, 0.0},
//     {0.0, -180.0 ,180.0},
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

void define_max_pwm()
{
// this section defines different max pwm values for each motor at different positions (with case_without radar)
  if (motor1.rpm != 0.0)
  {
    if (motor1.lastPostion>=0.0 && motor1.lastPostion <= 90.0 && motor1.direction == LOW)
    {
      PID_KP1 = 25.0;
      motor1.max_pwm = 233;
      motor3.max_pwm = 200;      
    }
    else if (motor1.lastPostion>=90.0 && motor1.lastPostion <= 180.0 && motor1.direction == LOW)
    {
      PID_KP1 = 17.0;
      motor1.max_pwm = 240;
      motor3.max_pwm = 200;
    }
    else if (motor1.lastPostion>=180.0 && motor1.lastPostion <= 270.0 && motor1.direction == LOW)
    {
      PID_KP1 = 15.0;
      motor1.max_pwm = 193;
      motor3.max_pwm = 200;
    }
    else if (motor1.lastPostion>=270.0 && motor1.lastPostion <= 360.0 && motor1.direction == LOW)
    {
      PID_KP1 = 16.0;
      motor1.max_pwm = 184;
      motor3.max_pwm = 200;
    }
    else if (motor1.lastPostion>=0.0 && motor1.lastPostion <= 90.0 && motor1.direction == HIGH)
    {
      PID_KP1 = 17.0;
      motor1.max_pwm = 167;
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
      motor1.max_pwm = 225;
      motor3.max_pwm = 200;
    }
    else if (motor1.lastPostion>=270.0 && motor1.lastPostion <= 360.0 && motor1.direction == HIGH)
    {
      PID_KP1 = 26.0;
      motor1.max_pwm = 205;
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
      motor2.max_pwm = 187;
      motor3.max_pwm = 200;
    }
    else if (motor2.lastPostion<=0.0 && motor2.lastPostion >=-180.0 && motor2.direction == LOW)
    {
      motor2.max_pwm = 235;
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

// void define_max_pwm()
// {
// // this section defines different max pwm values for each motor at different positions (with case_with radar)
//   if (motor1.rpm != 0.0)
//   {
//     if (motor1.lastPostion>=0.0 && motor1.lastPostion <= 90.0 && motor1.direction == LOW)
//     {
//       PID_KP1 = 26.5;
//       motor1.max_pwm = 220;
//       motor3.max_pwm = 200;      
//     }
//     else if (motor1.lastPostion>=90.0 && motor1.lastPostion <= 180.0 && motor1.direction == LOW)
//     {
//       PID_KP1 = 17.0;
//       motor1.max_pwm = 243;
//       motor3.max_pwm = 200;
//     }
//     else if (motor1.lastPostion>=180.0 && motor1.lastPostion <= 270.0 && motor1.direction == LOW)
//     {
//       PID_KP1 = 11.7;
//       motor1.max_pwm = 193;
//       motor3.max_pwm = 200;
//     }
//     else if (motor1.lastPostion>=270.0 && motor1.lastPostion <= 360.0 && motor1.direction == LOW)
//     {
//       PID_KP1 = 15.8;
//       motor1.max_pwm = 184;
//       motor3.max_pwm = 200;
//     }
//     else if (motor1.lastPostion>=0.0 && motor1.lastPostion <= 90.0 && motor1.direction == HIGH)
//     {
//       PID_KP1 = 16.0;
//       motor1.max_pwm = 160;
//       motor3.max_pwm = 200;     
//     }
//     else if (motor1.lastPostion>=90.0 && motor1.lastPostion <= 180.0 && motor1.direction == HIGH)
//     {
//       PID_KP1 = 14.0;
//       motor1.max_pwm = 173;
//       motor3.max_pwm = 200;
//     }
//     else if (motor1.lastPostion>=180.0 && motor1.lastPostion <= 270.0 && motor1.direction == HIGH)
//     {
//       PID_KP1 = 17.0;
//       motor1.max_pwm = 225;
//       motor3.max_pwm = 200;
//     }
//     else if (motor1.lastPostion>=270.0 && motor1.lastPostion <= 360.0 && motor1.direction == HIGH)
//     {
//       PID_KP1 = 27.5;
//       motor1.max_pwm = 205;
//       motor3.max_pwm = 200;
//     }
//     else
//     {
//       PID_KP1 = 17.0;
//       motor1.max_pwm = 200;
//       motor2.max_pwm = 200;
//       motor3.max_pwm = 200;
//     }
//   }

//   else if(motor2.rpm !=0)
//   {
//     if (motor2.lastPostion<=0.0 && motor2.lastPostion >=-180.0 && motor2.direction == HIGH)
//     {
//       PID_KP2 = 20.4;
//       motor2.max_pwm = 185;
//       motor3.max_pwm = 200;
//     }
//     else if (motor2.lastPostion<=0.0 && motor2.lastPostion >=-180.0 && motor2.direction == LOW)
//     {
//       PID_KP2 = 17.0;
//       motor2.max_pwm = 225;
//       motor3.max_pwm = 200;
//     }
//     else
//     {
//       PID_KP1 = 17.0;
//       motor1.max_pwm = 200;
//       motor2.max_pwm = 200;
//       motor3.max_pwm = 200;
//     }
//   }

//   else
//   {
//     PID_KP1 = 17.0;
//     motor1.max_pwm = 200;
//     motor2.max_pwm = 200;
//     motor3.max_pwm = 200;
//   }
// }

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

  // Serial.print(">motor 1 deltap: ");
  // Serial.println(motor1.deltaP);

  // Serial.print(">motor 2 deltap: ");
  // Serial.println(motor2.deltaP);

  // Serial.print(">motor 3 deltap: ");
  // Serial.println(motor3.deltaP);

  Serial.print(">RPM of motor 1:");
  Serial.println(motor1.rpm);

  Serial.print(">RPM of motor 2:");
  Serial.println(motor2.rpm);

  Serial.print(">RPM of motor 3:");
  Serial.println(motor3.rpm);

  Serial.print(">Motor 1 position error:");
  Serial.println(motor1.error);

  Serial.print(">Motor 2 position error:");
  Serial.println(motor2.error);

  Serial.print(">Motor 3 position error:");
  Serial.println(motor3.error);

  Serial.print(">Target index:");
  Serial.println(Target_position_Index);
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

  motor1.max_pwm = 200;
  motor2.max_pwm = 200;
  motor3.max_pwm = 200;
}

void loop()
{

  define_max_pwm();
  currentTime = millis(); // used to keep track of time passed to update the target position.

  // reads the individual counter values and
  motor1.encoderValue = readCounter(CS_PIN_1, motor1);
  long currentTime1 = millis();
  motor2.encoderValue = readCounter(CS_PIN_2, motor2);
  long currentTime2 = millis();
  motor3.encoderValue = readCounter(CS_PIN_3, motor3);
  long currentTime3 = millis();

  updateMotorPositions(motor1, motor2, motor3);

  // Calculate PID outputs for each motor
  motor1.pwm = calculatePID(motor1, Target_positions[Target_position_Index][0], currentTime1, PID_KP1, PID_KI1, PID_KD1);
  motor2.pwm = calculatePID(motor2, Target_positions[Target_position_Index][1], currentTime2, PID_KP2, PID_KI2, PID_KD2);
  motor3.pwm = calculatePID(motor3, Target_positions[Target_position_Index][2], currentTime3, PID_KP3, PID_KI3, PID_KD3);

  // Run the motors
  runMotor(motor1, dirPin1, pwmPin1);
  runMotor(motor2, dirPin2, pwmPin2);
  runMotor(motor3, dirPin3, pwmPin3);

  // Check if interval has passed
  if (currentTime - lastUpdateTime >= UPDATE_INTERVAL)
  {
    Target_position_Index++; // updates the target position after interval is up
    if (Target_position_Index >= Number_of_positions)
    {
      Target_position_Index = 0; // Loop back to the first position set
    }
    lastUpdateTime = currentTime; // Reset the last update time
  }

  Print_values();

  delay(20);
}