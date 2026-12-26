#include <Arduino.h>
#include <Joystick.h>


const int x_pin = 35;
const int y_pin = 34;
const int SAMPLE_DELAY = 50;

Calibration calibration;


void setup()
{
  Serial.begin(115200);

  Serial.println("Beginning Calibration");
  Serial.println("Release the joystick and leave it untouched.");
  Serial.println("Ensure joystick has been placed on a flat surface");
  delay(2500);

  calibration = calibrateJoystick(x_pin,y_pin);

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

  int valueX = analogRead(x_pin);
  int valueY = analogRead(y_pin);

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
