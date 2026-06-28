#define led_pin 7
#define ana_pin A1

void setup() {
  // put your setup code here, to run once:
  pinMode(led_pin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(led_pin, HIGH);
  float ana_value = analogRead(ana_pin);
  float voltage = ana_value *5 /1023;
  Serial.println(voltage);
}

