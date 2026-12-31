# Gesture-Controlled Robot

## Overview
A wireless robot controlled through hand gestures using an MPU6050 sensor. Hand movements are converted into commands and transmitted to the robot using 433 MHz RF modules.

## Components Used
- Arduino Nano
- Arduino Uno
- MPU6050 sensor
- 433 MHz RF transmitter and receiver
- HC-SR04 ultrasonic sensor
- L298N motor driver
- DC motors
- Battery

## Working
1. MPU6050 detects hand movements.
2. Arduino Nano converts movements into commands.
3. RF transmitter sends commands wirelessly.
4. Arduino Uno receives the commands.
5. L298N controls the robot's motors.
6. Ultrasonic sensor detects obstacles and stops forward movement.

## Gesture Controls

| Hand Movement | Robot Action |
|---|---|
| Tilt Forward | Forward |
| Tilt Backward | Backward |
| Tilt Left | Left |
| Tilt Right | Right |
| Neutral Position | Stop |

## Software and Libraries
- Arduino IDE
- Embedded C/C++
- RadioHead Library
- MPU6050 Library
- I2Cdevlib

## Conclusion
This project demonstrates wireless gesture-based robot control using Arduino, MPU6050 and RF communication.
