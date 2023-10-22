#include <MD_MAX72xx.h>
#include <Ultrasonic.h>
#include <math.h>

#define MODULE MD_MAX72XX::GENERIC_HW
#define CS_PIN 15
#define TRIGGER 5
#define ECHO 4
#define MAX_CM 357

MD_MAX72XX display = MD_MAX72XX(MODULE, CS_PIN);
Ultrasonic device(TRIGGER, ECHO);

float distance = 5;
uint8_t fullRows = 0, individualLeds = 0;

void setup() {

  display.begin();
  display.control(MD_MAX72XX::INTENSITY, 0);
}

void loop() {

  display.clear();
  
  distance = device.read();
  distance = distance / MAX_CM;
  distance = floor(distance * 64);

  fullRows = (int)distance / 8;
  individualLeds = (int)distance % 8;

  for(uint8_t i=0; i<fullRows; i++){
    display.setRow(i, 0xff);
  }

  for(uint8_t i=0; i<individualLeds; i++){
    display.setPoint(fullRows, i, true);
  }

  delay(250);
}
