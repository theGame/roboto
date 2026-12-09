#include "motor.h"

/* Initialize PINs */
namespace {
  // PWM control pin
  const uint8_t PWM1_PIN = 5;
  const uint8_t PWM2_PIN = 6;

  // 74HCT595N Chip pins
  const uint8_t SHCP_PIN = 2;
  const uint8_t EN_PIN   = 7;
  const uint8_t DATA_PIN = 8;
  const uint8_t STCP_PIN = 4; 

}

const uint8_t Forward = MotorCommands::Forward;
const uint8_t Backward = MotorCommands::Backward;
const uint8_t Turn_Left = MotorCommands::Turn_Left;
const uint8_t Turn_Right = MotorCommands::Turn_Right;
const uint8_t Top_Left = MotorCommands::Top_Left;
const uint8_t Bottom_Left = MotorCommands::Bottom_Left;
const uint8_t Top_Right = MotorCommands::Top_Right;
const uint8_t Bottom_Right = MotorCommands::Bottom_Right;
const uint8_t Stop = MotorCommands::Stop;
const uint8_t ContraClockwise = MotorCommands::ContraClockwise;
const uint8_t Clockwise = MotorCommands::Clockwise;

/* Setup motors pins */
void setupMotors() {
  pinMode(SHCP_PIN, OUTPUT);
  pinMode(EN_PIN,   OUTPUT);
  pinMode(DATA_PIN, OUTPUT);
  pinMode(STCP_PIN, OUTPUT);
  pinMode(PWM1_PIN, OUTPUT);
  pinMode(PWM2_PIN, OUTPUT);

  // 74HC595 OE is active-low. Drive it explicitly instead of relying on
  // the AVR's power-on-reset default of LOW.
  digitalWrite(EN_PIN, LOW);
}

/* Run the motor in different directions and at different speeds */
void motor(uint8_t Dir, uint8_t Speed) {
  analogWrite(PWM1_PIN, Speed);
  analogWrite(PWM2_PIN, Speed);

  digitalWrite(STCP_PIN, LOW);
  shiftOut(DATA_PIN, SHCP_PIN, MSBFIRST, Dir);
  digitalWrite(STCP_PIN, HIGH);
}

