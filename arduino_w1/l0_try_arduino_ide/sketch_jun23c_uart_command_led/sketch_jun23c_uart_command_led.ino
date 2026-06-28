#define baud 9600
#define led_pin 13


void setup() {
  // put your setup code here, to run once:
  Serial.begin(baud);
  Serial.println("begin uart between laptop & arrduino");
  pinMode(led_pin, OUTPUT);
}

void loop() {
  if (Serial.available() > 0){
    char received = Serial.read();
    if (received == '\n' || received == '\r') return;
    Serial.println(received);
    if (received == '1'){
      digitalWrite(led_pin, HIGH);
      Serial.println("You have just send command to turn on Led");
    } 
    else if (received == '0'){
      digitalWrite(led_pin, LOW);
      Serial.println("You have just send command to turn off Led");
    } 
    else if(received == '\n'){
      return;
    }
    else{
      Serial.println("your command is invalid, please check the command list(1: turnon, 0: turnoff)");
    }
  }  // put your main code here, to run repeatedly:

}
