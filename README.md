
Arduino Nano based line following robot using QTR sensors and PID control.
# Arduino Line Following Robot

## Project Overview

A two-wheeled autonomous line-following robot developed using an Arduino Nano, infrared sensor array and DC gear motors.

The robot detects a path using infrared sensors and adjusts its motor speeds to follow the line autonomously.

## Hardware Components

- Arduino Nano
- 5-channel QTR infrared sensor array
- current booster
- N20 DC gear motors
- Motor driver
- Robot chassis and wheels
- Battery supply

## Working Principle

The QTR sensor array detects the line by measuring the difference in infrared reflectance between the line and the surrounding surface.

The Arduino processes the sensor readings, estimates the robot's position relative to the line and adjusts the motor speeds to correct its direction.

## Control Algorithm

A PID-based control approach is used to calculate the correction required to keep the robot aligned with the path.

Initial tuning parameters:

| Parameter | Value |
|---|---:|
| Kp | 15|
| Kd | 3 |
| Base Speed | 120 |
| Maximum Speed | 255 |
| Turn Speed | 90 |

## Software and Tools

- Arduino IDE
- Embedded C/C++
- Arduino Nano
- QTR sensor library (if used in the implementation)

## Project Features

- Autonomous line tracking
- Infrared-based line detection
- Motor speed adjustment
- PID-based steering correction

## Challenges and Learning

- Understanding infrared sensor behaviour.
- Calibrating sensor readings.
- Tuning PID parameters for stable movement.
- Adjusting motor speeds to improve tracking performance.

## Future Improvements

- Improve PID tuning for different track configurations.
- Implement smoother turning behaviour.
- Test performance at different speeds.
- Explore additional sensor configurations.

## Project Media

Photos, circuit connections and demonstration videos will be added here.

---

*This project was developed as a hands-on exploration of autonomous mobile robotics, sensor integration and embedded programming.*
