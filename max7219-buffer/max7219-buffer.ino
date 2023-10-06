#include <MD_MAX72xx.h>

#define MODULE_TYPE MD_MAX72XX::GENERIC_HW
#define CS_PIN 15

MD_MAX72XX device = MD_MAX72XX(MODULE_TYPE, CS_PIN, 1);

//buffer will be displayed in reverse order, because columns rendered right to left
uint8_t buffer[] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};

void setup() {
  // put your setup code here, to run once:
  device.begin();
  device.control(MD_MAX72XX::INTENSITY, 0);
  device.setBuffer(7, 8, buffer);  //starting column >= size-1, to display full buffer
}

void loop() {
  // put your main code here, to run repeatedly:

}
