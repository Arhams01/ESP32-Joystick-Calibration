#include <Arduino.h>
#define x_pin 35
#define y_pin 34

int valueX = 0;
int valueY = 0;


void setup() {
  Serial.begin(115200);
}

void loop() {
  valueX = analogRead(x_pin);
  valueY = analogRead(y_pin);

  Serial.print("X = ");
  Serial.print(valueX);
  Serial.print(", Y = ");
  Serial.print(valueY);
  Serial.println();
  delay(500);

}
