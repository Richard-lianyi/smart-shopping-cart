void setup() {
  Serial.begin(9600);
  delay(3000);
}

void loop() {
  Serial.write('F');
  delay(5000);

  Serial.write('S');
  delay(3000);

  Serial.write('B');
  delay(5000);

  Serial.write('S');
  delay(3000);

  Serial.write('L');
  delay(5000);

  Serial.write('S');
  delay(3000);

  Serial.write('R');
  delay(5000);

  Serial.write('S');
  delay(5000);
}