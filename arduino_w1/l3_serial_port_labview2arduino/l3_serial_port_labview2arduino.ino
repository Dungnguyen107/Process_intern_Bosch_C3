#define ledpin 13

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(ledpin, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  if (Serial.available()>0){
    char c = Serial.read();

    if (c == 'H'){
      digitalWrite(ledpin, HIGH);
    } else if (c == 'L'){
      digitalWrite(ledpin, LOW);
    }
  }
}
