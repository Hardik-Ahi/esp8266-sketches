#include <MD_Parola.h>
#include <MD_MAX72xx.h>

#define MODULE_TYPE MD_MAX72XX::GENERIC_HW
#define CS_PIN 15

//because the zone is flipped upside-down and leftside-right
#define ALIGNMENT ::PA_RIGHT
#define ZONE_UPDOWN ::PA_FLIP_UD
#define ZONE_LEFTRIGHT ::PA_FLIP_LR

#define LEFT_RIGHT ::PA_SCROLL_RIGHT

MD_Parola device = MD_Parola(MODULE_TYPE, CS_PIN, 1);

void setup() {
  // put your setup code here, to run once:
  device.begin();
  device.setIntensity(0);
  
  //rectifying the display orientation
  device.setZoneEffect(0, true, ZONE_UPDOWN);
  device.setZoneEffect(0, true, ZONE_LEFTRIGHT);


  //device.displayText("animation", ALIGNMENT, 250, 0, LEFT_RIGHT, LEFT_RIGHT);  //for multiple zones
  device.displayScroll("scroll", ALIGNMENT, PA_SCROLL_RIGHT, 200);  //for one zone
}

void loop() {
  // put your main code here, to run repeatedly:
  if(device.displayAnimate()){
    device.displayReset();
  }
}
