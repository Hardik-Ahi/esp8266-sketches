void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial.setTimeout(100);  //after this much time, some read/write functions will terminate (return).
}

String string;

void loop() {
  // put your main code here, to run repeatedly:
  while(Serial.available() == 0){
    Serial.println("Enter some data");
    delay(500);
  }
  string = Serial.readString();
  Serial.print("I have read: ");
  Serial.print(string);
}
