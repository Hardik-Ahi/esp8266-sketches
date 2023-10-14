#include <MD_MAX72xx.h>

#define CS_PIN 15
#define HARDWARE MD_MAX72XX::GENERIC_HW
#define COL 7
#define SIZE 8

MD_MAX72XX device = MD_MAX72XX(HARDWARE, CS_PIN, 1);

uint8_t frame_1[] = {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00};
uint8_t frame_2[] = {0x00, 0x00, 0x24, 0x00, 0x00, 0x24, 0x00, 0x00};
uint8_t frame_3[] = {0x00, 0x42, 0x00, 0x00, 0x00, 0x00, 0x42, 0x00};
uint8_t frame_4[] = {0x81, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x81};

uint8_t j_1[] = {0x02, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0x40};
uint8_t j_2[] = {0x04, 0x00, 0x80, 0x00, 0x00, 0x01, 0x00, 0x20};
uint8_t j_3[] = {0x08, 0x00, 0x00, 0x80, 0x01, 0x00, 0x00, 0x10};
uint8_t j_4[] = {0x10, 0x00, 0x00, 0x01, 0x80, 0x00, 0x00, 0x08};
uint8_t j_5[] = {0x20, 0x00, 0x01, 0x00, 0x00, 0x80, 0x00, 0x04};
uint8_t j_6[] = {0x40, 0x01, 0x00, 0x00, 0x00, 0x00, 0x80, 0x02};

uint8_t frame = 1, frameAdd = 1;
bool framesDone = false;
uint8_t journey = 1;

void setup() {
  // put your setup code here, to run once:
  device.begin();
  device.control(MD_MAX72XX::INTENSITY, 0);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(!framesDone){

    if(frame < 1){
      frame = 1;
      frameAdd = 1;
    }
    switch(frame){
      case 1:
        device.setBuffer(COL, SIZE, frame_1);
        break;
      case 2:
        device.setBuffer(COL, SIZE, frame_2);
        break;
      case 3:
        device.setBuffer(COL, SIZE, frame_3);
        break;
      case 4:
        device.setBuffer(COL, SIZE, frame_4);
        if(journey > 1){
          journey = 1;
        }
        else{
          framesDone = true;
        }
        break;
    }
    frame += frameAdd;
  }
  else{
    switch(journey){
      case 1:
        device.setBuffer(COL, SIZE, j_1);
        break;
      case 2:
        device.setBuffer(COL, SIZE, j_2);
        break;
      case 3:
        device.setBuffer(COL, SIZE, j_3);
        break;
      case 4:
        device.setBuffer(COL, SIZE, j_4);
        break;
      case 5:
        device.setBuffer(COL, SIZE, j_5);
        break;
      case 6:
        device.setBuffer(COL, SIZE, j_6);
        framesDone = false;
        frame = 4;
        frameAdd = -1;
        break;
    }
    journey++;
  }

  delay(250);

}
