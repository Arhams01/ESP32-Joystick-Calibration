#pragma once
#include <Arduino.h>

struct Calibration
{
  float centreX;
  float centreY;
  float dx;
  float dy;
  bool valid;
};


/**
 * @brief Calibrates a two-axis analog joystick.
 *
 * @param x_pin GPIO pin connected to the X-axis.
 * @param y_pin GPIO pin connected to the Y-axis.
 * @return Calibration containing centre values,
 *         dead zones and calibration validity.
 */
Calibration calibrateJoystick(int x_pin, int y_pin);


/**
 * @brief Converts a 12-bit ADC reading into a normalized value.
 *
 * @param rawValue Raw ADC reading from 0 to 4095.
 * @param centre Calibrated resting position.
 * @param deadzone Neutral region around the centre.
 * @return Normalized displacement from -100 to 100.
 */
float normalize(int rawValue, float centre, float deadzone);