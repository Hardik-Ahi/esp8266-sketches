#include <Ultrasonic.h>

//max cm distance: 357
//max inch distance: 140

#define TRIGGER 12
#define ECHO 14

Ultrasonic device = Ultrasonic(TRIGGER, ECHO);
float distance;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  distance = device.read(INC);
  Serial.print("\nnormalized distance is: ");
  Serial.println(distance/140, 6);
  delay(1000);
}
