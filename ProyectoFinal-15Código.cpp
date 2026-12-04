#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 display(128, 64, &Wire, -1);
#define PIN 4
unsigned long ultimo = 0;
int bpm = 0;

void setup(){
  Wire.begin(8,9);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  pinMode(PIN, INPUT_PULLDOWN);
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.print("Iniciando...");
  display.display();
  delay(1000);
}

void loop(){
  int v = analogRead(PIN);
  if(v > 200 && millis() - ultimo > 350){
    int intervalo = millis() - ultimo;
    ultimo = millis();
    if(intervalo > 300 && intervalo < 1200){
      bpm = 60000 / intervalo;
    }
  }
  if(millis() - ultimo > 2000) bpm = 0;

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(0,0);
  display.print("BPM:");
  display.setTextSize(3);
  display.setCursor(0,15);
  display.print(bpm);
  display.setTextSize(1);
  display.setCursor(0,50);
  display.print("v:");
  display.print(v);
  display.display();
}
