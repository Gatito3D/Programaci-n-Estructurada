#define DOPPLER_PIN 4
void setup() {
  Serial.begin(115200);
  Serial.println("Doppler iniciando...");
}
void loop() {
  int senal = analogRead(DOPPLER_PIN);
  Serial.println(senal);
  delay(50);
}
