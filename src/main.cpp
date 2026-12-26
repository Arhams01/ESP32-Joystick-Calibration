#include <Arduino.h>
#include <Joystick.h>


const int X_PIN = 35;
const int Y_PIN = 34;
const int SAMPLE_DELAY = 50;

Calibration calibration;

void sendJoystickData(int rawX, int rawY, float normalizedX, float normalizedY)
{
  Serial.printf("{\"type\":\"joystick\",\"rawX\":%d,\"rawY\":%d,\"normalizedX\":%.2f,\"normalizedY\":%.2f}\n",
  rawX,
  rawY,
  normalizedX,
  normalizedY);
}

void sendCalibrationData(const Calibration& cal)
{
  Serial.printf("{\"type\":\"calibration\",\"centreX\":%.2f,\"centreY\":%.2f,\"dx\":%.2f,\"dy\":%.2f,\"valid\":%s}\n",
  cal.centreX,
  cal.centreY,
  cal.dx,
  cal.dy,
  cal.valid ? "true" : "false");  
}

void sendStatus(const char* message)
{
  Serial.printf("{\"type\":\"status\",\"message\":\"%s\"}\n",message);
}

void setup()
{
  Serial.begin(115200);

  sendStatus("Beginning Calibration");
  sendStatus("Release the joystick and leave it untouched.");
  sendStatus("Ensure joystick has been placed on a flat surface");
  delay(2500);

  calibration = calibrateJoystick(X_PIN,Y_PIN);

  sendCalibrationData(calibration);

  delay(1500);
  if (calibration.valid)
  {
    sendStatus("Calibration successful. Beginning measurements.");
    delay(1500);
  }
  else
  {
    sendStatus("Calibration failed.");
  }
}

void loop()
{

  if (!calibration.valid)
  {
    sendStatus("Calibration failed. Please Restart");
    delay(1000);
    return;
  }

  int valueX = analogRead(X_PIN);
  int valueY = analogRead(Y_PIN);

  float normalizedX = normalize(valueX, calibration.centreX, calibration.dx);
  float normalizedY = normalize(valueY, calibration.centreY, calibration.dy);

  sendJoystickData(valueX,valueY,normalizedX,normalizedY);

  delay(SAMPLE_DELAY);
}
