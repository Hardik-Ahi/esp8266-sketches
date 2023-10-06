#include <MD_MAX72xx.h>

#define HARDWARE_TYPE MD_MAX72XX::GENERIC_HW
#define MAX_DEVICES 1
#define CS_PIN 15
#define INTENSE MD_MAX72XX::INTENSITY

MD_MAX72XX object = MD_MAX72XX(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);


uint8_t value = 255;
uint8_t rowAdd = 1, colAdd = 0;
uint8_t rowVal = 0, colVal = 0;

void setup() {
  // put your setup code here, to run once:
  object.begin();  //initialize some hidden un-initialized parameters

  object.control(0, INTENSE, 0);  //set intensity to lowest

  //draw a square
  /*object.setRow(0, value);
  object.setColumn(7, value);
  object.setRow(7, value);
  object.setColumn(0, value);*/

  //draw corners of a square
  /*object.setPoint(0, 0, true);
  object.setPoint(0, 7, true);
  object.setPoint(7, 0, true);
  object.setPoint(7, 7, true);*/
  
  object.setPoint(0, 0, true);
}

//tracing the edges of the square
void loop() {
  // put your main code here, to run repeatedly:
  delay(250);

  object.setPoint(rowVal, colVal, false);
  if(rowVal == 7 && colVal == 0){
    rowAdd = 0;
    colAdd = 1;
  }
  else if(rowVal == 7 && colVal == 7){
    rowAdd = -1;
    colAdd = 0;
  }
  else if(rowVal == 0 && colVal == 7){
    rowAdd = 0;
    colAdd = -1;
  }
  else if(rowVal == 0 && colVal == 0){
    rowAdd = 1;
    colAdd = 0;
  }
  rowVal += rowAdd;
  colVal += colAdd;
  object.setPoint(rowVal, colVal, true);
}
