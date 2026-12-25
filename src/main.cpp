#include <Arduino.h>
#define x_pin 35
#define y_pin 34

int valueX = 0;
int valueY = 0;

const int NUM_TRIALS = 5;
const int NUM_SAMPLES = 100;
const int CAL_SAMPLE_DELAY = 10;
const int SAMPLE_DELAY = 50;
const int DZ_SAFETY_MARGIN = 15;
const int ADC_MAX = 4095;
const int MIN_CENTRE = 1500;
const int MAX_CENTRE = 2500;
const int MAX_DEADZONE = 200;

struct Calibration
{
  float centreX;
  float centreY;
  float dx;
  float dy;
  bool valid;
};

Calibration calibration;

Calibration calibrateJoystick()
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
      valueX = analogRead(x_pin);
      valueY = analogRead(y_pin);

      sumX += valueX;
      sumY += valueY;

      if (valueX > maxX)
      {
        maxX = valueX;
      }

      if (valueX < minX)
      {
        minX = valueX;
      }

      if (valueY > maxY)
      {
        maxY = valueY;
      }

      if (valueY < minY)
      {
        minY = valueY;
      }
      delay(CAL_SAMPLE_DELAY);
    }
    float avgX = (float)sumX / NUM_SAMPLES;
    float avgY = (float)sumY / NUM_SAMPLES;

    totalX += avgX;
    totalY += avgY;
    if (maxX > cali_maxX)
    {
      cali_maxX = maxX;
    }

    if (minX < cali_minX)
    {
      cali_minX = minX;
    }

    if (maxY > cali_maxY)
    {
      cali_maxY = maxY;
    }

    if (minY < cali_minY)
    {
      cali_minY = minY;
    }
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

void setup()
{
  Serial.begin(115200);

  Serial.println("Beginning Calibration");
  Serial.println("Release the joystick and leave it untouched.");
  Serial.println("Ensure joystick has been placed on a flat surface");
  delay(2500);

  calibration = calibrateJoystick();

  Serial.print("Centre X: ");
  Serial.println(calibration.centreX);

  Serial.print("Centre Y: ");
  Serial.println(calibration.centreY);

  Serial.print("Deadzone X: ");
  Serial.println(calibration.dx);

  Serial.print("Deadzone Y: ");
  Serial.println(calibration.dy);
  if (calibration.valid)
  {
    Serial.println("Calibration successful. Beginning measurements.");
  }
  else
  {
    Serial.println("Calibration failed.");
  }
}

void loop()
{

  if (!calibration.valid)
  {
    Serial.println("Calibration failed. Please Restart");
    delay(1000);
    return;
  }

  valueX = analogRead(x_pin);
  valueY = analogRead(y_pin);

  float normalizedX = normalize(valueX, calibration.centreX, calibration.dx);
  float normalizedY = normalize(valueY, calibration.centreY, calibration.dy);

  Serial.print("Raw X: ");
  Serial.print(valueX);
  Serial.print(" || ");
  Serial.print("Normalized X: ");
  Serial.println(normalizedX);

  Serial.print("Raw Y: ");
  Serial.print(valueY);
  Serial.print(" || ");
  Serial.print("Normalized Y: ");
  Serial.println(normalizedY);

  delay(SAMPLE_DELAY);
}
