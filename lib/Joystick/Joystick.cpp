#include "Joystick.h"

const int NUM_TRIALS = 5;
const int NUM_SAMPLES = 100;
const int CAL_SAMPLE_DELAY = 10;
const int DZ_SAFETY_MARGIN = 15;
const int ADC_MAX = 4095;
const int MIN_CENTRE = 1500;
const int MAX_CENTRE = 2500;
const int MAX_DEADZONE = 200;

Calibration calibrateJoystick(int x_pin, int y_pin)
{
  Calibration result{};
  float totalX = 0.0;
  float totalY = 0.0;

  int cali_maxX = 0;
  int cali_minX = ADC_MAX;

  int cali_maxY = 0;
  int cali_minY = ADC_MAX;

  for (int trials = 0; trials < NUM_TRIALS; trials++)
  {
    int sumX = 0;
    int sumY = 0;
    int minX = ADC_MAX;
    int maxX = 0;
    int minY = ADC_MAX;
    int maxY = 0;
    for (int i = 0; i < NUM_SAMPLES; i++)
    {
      int valueX = analogRead(x_pin);
      int valueY = analogRead(y_pin);

      sumX += valueX;
      sumY += valueY;

      maxX = max(valueX,maxX);
      minX = min(valueX,minX);
      maxY = max(valueY,maxY);
      minY = min(valueY,minY);

      delay(CAL_SAMPLE_DELAY);
    }
    float avgX = (float)sumX / NUM_SAMPLES;
    float avgY = (float)sumY / NUM_SAMPLES;

    totalX += avgX;
    totalY += avgY;

    cali_maxX = max(maxX,cali_maxX);
    cali_minX = min(minX,cali_minX);
    cali_maxY = max(maxY, cali_maxY);
    cali_minY = min(minY, cali_minY);

  }
  result.centreX = totalX / NUM_TRIALS;
  result.centreY = totalY / NUM_TRIALS;

  result.dx = max(cali_maxX - result.centreX, result.centreX - cali_minX) + DZ_SAFETY_MARGIN;
  result.dy = max(cali_maxY - result.centreY, result.centreY - cali_minY) + DZ_SAFETY_MARGIN;

  if (result.centreX > MAX_CENTRE ||
      result.centreX < MIN_CENTRE ||
      result.centreY > MAX_CENTRE ||
      result.centreY < MIN_CENTRE ||
      result.dx > MAX_DEADZONE ||
      result.dy > MAX_DEADZONE ||
      result.dy < 0 ||
      result.dx < 0)
  {
    result.valid = false;
  }
  else
  {
    result.valid = true;
  }

  return result;
}

float normalize(int rawValue, float centre, float deadzone)
{
  float displacement = rawValue - centre;
  if ((ADC_MAX - centre - deadzone) <= 0 || (centre - deadzone) <= 0)
  {
    return 0.0f;
  }
  if (abs(displacement) <= deadzone)
  {
    return 0.0;
  }
  else if (displacement > 0)
  {
    return ((displacement - deadzone) / (ADC_MAX - centre - deadzone)) * 100;
  }
  else
  {
    return ((displacement + deadzone) / (centre - deadzone)) * 100;
  }
}
