#include <Arduino.h>
#define x_pin 35
#define y_pin 34

int valueX = 0;
int valueY = 0;


float centreX;
float centreY;
float dx;
float dy;



void setup() {
  Serial.begin(115200);

  float totalX = 0.0;  
  float totalY = 0.0;

  int cali_maxX = 0;
  int cali_minX = 4095;

  int cali_maxY = 0;
  int cali_minY = 4095;


  Serial.println("Beginning Calibration");
  Serial.println("Release the joystick and leave it untouched.");
  Serial.println("Ensure joystick has been placed on a flat surface");
  delay(2500);

  for(int trials = 0; trials < 3; trials++){
    int sumX = 0;
    int sumY = 0;
    int minX = 4095;
    int maxX = 0;
    int minY = 4095;
    int maxY = 0;
    for(int i=0; i < 100; i++){
    valueX = analogRead(x_pin);
    valueY = analogRead(y_pin);

    sumX += valueX;
    sumY += valueY;

    if (valueX > maxX){
      maxX = valueX;
    }

    if (valueX < minX){
      minX = valueX;
    }

    if (valueY > maxY){
      maxY = valueY;
    }

    if (valueY < minY){
      minY= valueY;
    }
    delay(10);
  }
  float avgX = sumX/100.0;
  float avgY = sumY/100.0;

  totalX += avgX;
  totalY += avgY;
  if (maxX > cali_maxX){
      cali_maxX = maxX;
  }

  if (minX < cali_minX){
      cali_minX = minX;
  }

  if (maxY > cali_maxY){
      cali_maxY = maxY;
  }

  if (minY < cali_minY){
      cali_minY = minY;
  }
  }
  centreX = totalX / 3.0;
  centreY = totalY / 3.0;

  dx = max(cali_maxX - centreX, centreX - cali_minX) + 15;
  dy = max(cali_maxY - centreY, centreY - cali_minY) + 15;

  Serial.print("Centre X: ");
  Serial.println(centreX);

  Serial.print("Centre Y: ");
  Serial.println(centreY);

  Serial.print("Deadzone X: ");
  Serial.println(dx);

  Serial.print("Deadsone Y: ");
  Serial.println(dy);
  delay(5000);
  Serial.println("Calibration Complete, Beginning Measurements");
  delay(2500);
}






void loop() {

  int sumX = 0;
  int sumY = 0;

  int minX = 4095;
  int maxX = 0;

  int minY = 4095;
  int maxY = 0;



  for(int i=0; i < 100; i++){
    valueX = analogRead(x_pin);
    valueY = analogRead(y_pin);

    sumX += valueX;
    sumY += valueY;

    if (valueX > maxX){
      maxX = valueX;
    }

    if (valueX < minX){
      minX = valueX;
    }

    if (valueY > maxY){
      maxY = valueY;
    }

    if (valueY < minY){
      minY= valueY;
    }


    Serial.print("X = ");
    Serial.print(valueX);

    Serial.print(", Y = ");
    Serial.print(valueY);

    Serial.println();
    delay(50);
  }
  float avgX = sumX/100.0;
  float avgY = sumY/100.0;

  int rangeX = maxX - minX;
  int rangeY = maxY - minY;

  Serial.print("Average X = ");
  Serial.print(avgX);
  Serial.print(", Average Y = ");
  Serial.println(avgY);

  Serial.print("Max X = ");
  Serial.print(maxX);
  Serial.print(", Min X = ");
  Serial.println(minX);

  Serial.print("Max Y = ");
  Serial.print(maxY);
  Serial.print(", Min Y = ");
  Serial.println(minY);

  Serial.print("X-Range: ");
  Serial.println(rangeX);

  Serial.print("Y-Range: ");
  Serial.println(rangeY);

  delay(5000);

}
