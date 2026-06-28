#define led_pin 13

String cmd = "";
  
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(led_pin, OUTPUT);
}

void loop() {
  if (Serial.available()>0){
    cmd = Serial.readStringUntil('\n');
    if (cmd == "on"){
      digitalWrite(led_pin, HIGH);
      Serial.print("Your command is: ");
      Serial.println(cmd);
    } else if (cmd == "off"){
      digitalWrite(led_pin, LOW);
      Serial.print("Your command is: ");
      Serial.println(cmd);
    }
  }
}
