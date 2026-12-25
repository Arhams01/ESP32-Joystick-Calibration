#include <Arduino.h>
#define x_pin 35
#define y_pin 34

int valueX = 0;
int valueY = 0;


void setup() {
  Serial.begin(115200);
}

void loop() {

  int sumX = 0;
  int sumY = 0;

  for(int i=0; i < 100; i++){
    valueX = analogRead(x_pin);
    valueY = analogRead(y_pin);

    sumX += valueX;
    sumY += valueY;

    Serial.print("X = ");
    Serial.print(valueX);

    Serial.print(", Y = ");
    Serial.print(valueY);

    Serial.println();
    delay(50);
  }
  float avgX = sumX/100.0;
  float avgY = sumY/100.0;

  Serial.print("Average X = ");
  Serial.print(avgX);
  Serial.print(", Average Y = ");
  Serial.println(avgY);
  delay(5000);

}
