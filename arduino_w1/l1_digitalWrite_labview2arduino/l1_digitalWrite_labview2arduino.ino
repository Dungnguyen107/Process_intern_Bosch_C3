#define led_pin 13

void setup() {
  pinMode(led_pin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  if(Serial.available()>0){
    char r = Serial.read();
    if (r == '1'){
      digitalWrite(led_pin, HIGH);
    } else if (r == '0'){
      digitalWrite(led_pin, LOW);
    }
  }
}
