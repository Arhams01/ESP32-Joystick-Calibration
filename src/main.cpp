#include <Arduino.h>
#define x_pin 35
#define y_pin 34

int valueX = 0;
int valueY = 0;

float centreX;
float centreY;
float dx;
float dy;

const int NUM_TRIALS = 5;
const int NUM_SAMPLES = 100;
const int CAL_SAMPLE_DELAY = 10;
const int SAMPLE_DELAY = 50;
const int DZ_SAFETY_MARGIN = 15;
const int ADC_MAX = 4095;

float normalize(int rawValue, float centre, float deadzone){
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

  float totalX = 0.0;
  float totalY = 0.0;

  int cali_maxX = 0;
  int cali_minX = ADC_MAX;

  int cali_maxY = 0;
  int cali_minY = ADC_MAX;

  Serial.println("Beginning Calibration");
  Serial.println("Release the joystick and leave it untouched.");
  Serial.println("Ensure joystick has been placed on a flat surface");
  delay(2500);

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
  centreX = totalX / NUM_TRIALS;
  centreY = totalY / NUM_TRIALS;

  dx = max(cali_maxX - centreX, centreX - cali_minX) + DZ_SAFETY_MARGIN;
  dy = max(cali_maxY - centreY, centreY - cali_minY) + DZ_SAFETY_MARGIN;

  Serial.print("Centre X: ");
  Serial.println(centreX);

  Serial.print("Centre Y: ");
  Serial.println(centreY);

  Serial.print("Deadzone X: ");
  Serial.println(dx);

  Serial.print("Deadzone Y: ");
  Serial.println(dy);
  delay(5000);
  Serial.println("Calibration Complete, Beginning Measurements");
  delay(2500);
}

void loop()
{

  valueX = analogRead(x_pin);
  valueY = analogRead(y_pin);

  float normalizedX = normalize(valueX,centreX,dx);
  float normalizedY = normalize(valueY,centreY,dy);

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
