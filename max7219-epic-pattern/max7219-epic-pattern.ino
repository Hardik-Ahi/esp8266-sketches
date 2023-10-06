#include <MD_MAX72xx.h>

#define MODULE_TYPE MD_MAX72XX::GENERIC_HW
#define CS_PIN 15

MD_MAX72XX device = MD_MAX72XX(MODULE_TYPE, CS_PIN, 1);

enum status{topLeft, topRight, bottomRight, bottomLeft};

class Dot{
  public:
    uint8_t rowVal, colVal;
    uint8_t rowEnd, colEnd;  //for continuing the pattern
    int stat;
    bool incoming, journey = false;
    uint8_t rowAdd, colAdd;
    uint8_t journeyRowEnd, journeyColEnd;

    void setStatus(int s, bool in){
      this->stat = s;
      this->incoming = in;
      
      if(this->stat == topLeft){
        this->rowVal = in == false ? 4 : 7;
        this->colVal = in == false ? 3 : 0;
        this->rowEnd = in == false ? 7 : 4;
        this->colEnd = in == false ? 0 : 3;

        this->rowAdd = in == false ? 1 : -1;
        this->colAdd = in == false ? -1 : 1;
      }
      else if(this->stat == topRight){
        this->rowVal = in == false ? 4 : 7;
        this->colVal = in == false ? 4 : 7;
        this->rowEnd = in == false ? 7 : 4;
        this->colEnd = in == false ? 7 : 4;

        this->rowAdd = in == false ? 1 : -1;
        this->colAdd = in == false ? 1 : -1;
      }
      else if(this->stat == bottomRight){
        this->rowVal = in == false ? 3 : 0;
        this->colVal = in == false ? 4 : 7;
        this->rowEnd = in == false ? 0 : 3;
        this->colEnd = in == false ? 7 : 4;

        this->rowAdd = in == false ? -1 : 1;
        this->colAdd = in == false ? 1 : -1;
      }
      else if(this->stat == bottomLeft){
        this->rowVal = in == false ? 3 : 0;
        this->colVal = in == false ? 3 : 0;
        this->rowEnd = in == false ? 0 : 3;
        this->colEnd = in == false ? 0 : 3;

        this->rowAdd = in == false ? -1 : 1;
        this->colAdd = in == false ? -1 : 1;
      }
    }

    void setJourney(Dot d1){
      if(this->incoming == false){
        this->journeyRowEnd = d1.rowEnd;
        this->journeyColEnd = d1.colEnd;
      }
    }

    void update(){
      if(this->incoming == false && this->rowVal == this->rowEnd && this->colVal == this->colEnd){
        this->journey = true;
      }
      else if(this->incoming == true && this->rowVal == this->rowEnd && this->colVal == this->colEnd){
        setStatus(this->stat, false);
      }
      if(this->journey == true){
        if(this->rowVal == this->journeyRowEnd && this->colVal == this->journeyColEnd){
          this->journey = false;
          setStatus((this->stat+1)%4, true);
        }
        else if(this->stat == topLeft){
          this->rowAdd = 0;
          this->colAdd = 1;
        }
        else if(this->stat == topRight){
          this->rowAdd = -1;
          this->colAdd = 0;
        }
        else if(this->stat == bottomRight){
          this->rowAdd = 0;
          this->colAdd = -1;
        }
        else if(this->stat == bottomLeft){
          this->rowAdd = 1;
          this->colAdd = 0;
        }
      }
      this->rowVal += this->rowAdd;
      this->colVal += this->colAdd;
    }

};

Dot tLeft = Dot();
Dot tRight = Dot();
Dot bRight = Dot();
Dot bLeft = Dot();

void setup() {
  // put your setup code here, to run once:
  device.begin();
  device.control(MD_MAX72XX::INTENSITY, 0);

  tLeft.setStatus(0, false);
  tRight.setStatus(1, false);
  bRight.setStatus(2, false);
  bLeft.setStatus(3, false);
}

void loop() {
  // put your main code here, to run repeatedly:
  tLeft.setJourney(tRight);
  tRight.setJourney(bRight);
  bRight.setJourney(bLeft);
  bLeft.setJourney(tLeft);

  device.setPoint(tLeft.rowVal, tLeft.colVal, true);
  device.setPoint(tRight.rowVal, tRight.colVal, true);
  device.setPoint(bRight.rowVal, bRight.colVal, true);
  device.setPoint(bLeft.rowVal, bLeft.colVal, true);
  delay(250);

  device.setPoint(tLeft.rowVal, tLeft.colVal, false);
  device.setPoint(tRight.rowVal, tRight.colVal, false);
  device.setPoint(bRight.rowVal, bRight.colVal, false);
  device.setPoint(bLeft.rowVal, bLeft.colVal, false);

  tLeft.update();
  tRight.update();
  bRight.update();
  bLeft.update();

}
