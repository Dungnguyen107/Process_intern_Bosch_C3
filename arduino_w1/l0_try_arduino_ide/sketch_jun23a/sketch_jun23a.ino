#define LED_PIN 13
#define BUTTON_PIN 2

void setup() {
  // put your setup code here, to run once:
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  // put your main code here, to run repeatedly:
  int button_state = digitalRead(BUTTON_PIN);
  if (button_state == LOW){
    digitalWrite(LED_PIN, HIGH);
  }
  if (button_state == HIGH){
    digitalWrite(LED_PIN, LOW);
  }
}
