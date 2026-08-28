/*
 * Project: Autonomous Arduino Line Following Robot Car
 * Platform: Arduino UNO R3 (Microchip ATmega328P)
 * Motor Driver: L298N Dual H-Bridge Driver
 * Sensors: Dual Infrared (IR) TCRT5000 Tracking Sensors
 * Author: Muhammad Musa Qureshi
 */

// IR Sensor Pins
#define IR_SENSOR_RIGHT 11
#define IR_SENSOR_LEFT 12

// L298N Motor Driver Pins (PWM & Direction Control)
const int enableRight = 10;
const int rightMotorForwardPin = 9;
const int rightMotorReversePin = 8;

const int enableLeft = 5;
const int leftMotorForwardPin = 6;
const int leftMotorReversePin = 7;

// Operational Speed Constants (PWM 0-255)
const int LEFT_MOTOR_SPEED = 120;
const int RIGHT_MOTOR_SPEED = 100;

void setup() {
    // Pin Mode Setup for Motor Driver
    pinMode(leftMotorForwardPin, OUTPUT);
    pinMode(leftMotorReversePin, OUTPUT);
    pinMode(enableLeft, OUTPUT);

    pinMode(rightMotorForwardPin, OUTPUT);
    pinMode(rightMotorReversePin, OUTPUT);
    pinMode(enableRight, OUTPUT);

    // Initial State: Motors Stopped
    digitalWrite(leftMotorForwardPin, LOW);
    digitalWrite(leftMotorReversePin, LOW);
    analogWrite(enableLeft, 0);

    digitalWrite(rightMotorForwardPin, LOW);
    digitalWrite(rightMotorReversePin, LOW);
    analogWrite(enableRight, 0);

    // IR Sensors as Input
    pinMode(IR_SENSOR_LEFT, INPUT);
    pinMode(IR_SENSOR_RIGHT, INPUT);

    Serial.begin(9600);
}

void RotateMotors(int leftSensor, int rightSensor) {
    // Case 1: Both sensors on white surface -> Move Straight Forward
    if (leftSensor == 0 && rightSensor == 0) {
        digitalWrite(rightMotorForwardPin, HIGH);
        digitalWrite(rightMotorReversePin, LOW);
        digitalWrite(leftMotorForwardPin, HIGH);
        digitalWrite(leftMotorReversePin, LOW);
    }
    // Case 2: Left sensor detects black line -> Turn Left (Right Motor ON, Left Motor OFF)
    else if (leftSensor == 1 && rightSensor == 0) {
        digitalWrite(rightMotorForwardPin, HIGH);
        digitalWrite(rightMotorReversePin, LOW);
        digitalWrite(leftMotorForwardPin, LOW);
        digitalWrite(leftMotorReversePin, LOW);
    }
    // Case 3: Right sensor detects black line -> Turn Right (Left Motor ON, Right Motor OFF)
    else if (leftSensor == 0 && rightSensor == 1) {
        digitalWrite(leftMotorForwardPin, HIGH);
        digitalWrite(leftMotorReversePin, LOW);
        digitalWrite(rightMotorForwardPin, LOW);
        digitalWrite(rightMotorReversePin, LOW);
    }
    // Case 4: Both sensors on black line / Off-track -> Full Stop
    else {
        digitalWrite(rightMotorForwardPin, LOW);
        digitalWrite(rightMotorReversePin, LOW);
        digitalWrite(leftMotorForwardPin, LOW);
        digitalWrite(leftMotorReversePin, LOW);
    }

    // Apply Calibrated PWM Speeds
    analogWrite(enableLeft, LEFT_MOTOR_SPEED);
    analogWrite(enableRight, RIGHT_MOTOR_SPEED);
}

void loop() {
    int leftState = digitalRead(IR_SENSOR_LEFT);
    int rightState = digitalRead(IR_SENSOR_RIGHT);

    RotateMotors(leftState, rightState);
}