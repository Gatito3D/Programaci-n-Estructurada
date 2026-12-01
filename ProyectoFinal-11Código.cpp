#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define DOPPLER_PIN 4  // tu cable blanco soldado

// --- Para BPM ---
int threshold = 1500; // súbelo si marca de más, bájalo si no marca
unsigned long lastBeat = 0;
int bpm = 0;
int beats[5];
int beatIndex = 0;
int signal = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(8, 9); // tus pines soldados

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED no encontrado");
    while(1);
  }
  
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 20);
  display.println("DOPPLER");
  display.setCursor(10, 40);
  display.println("LISTO!");
  display.display();
  delay(2000);

  // Inicializa beats
  for(int i=0;i<5;i++) beats[i]=150;
}

void loop() {
  signal = analogRead(DOPPLER_PIN); // 0-4095

  // Detección simple de pico
  if(signal > threshold) {
    unsigned long now = millis();
    if(now - lastBeat > 300) { // no más de 200 BPM
      unsigned long interval = now - lastBeat;
      if(lastBeat != 0 && interval > 400 && interval < 1200) { // 50-150 BPM fetal
        int currentBPM = 60000 / interval;
        beats[beatIndex] = currentBPM;
        beatIndex = (beatIndex + 1) % 5;
        
        // promedio
        int sum=0;
        for(int i=0;i<5;i++) sum+=beats[i];
        bpm = sum / 5;
      }
      lastBeat = now;
    }
  }

  // Pantalla
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.print("Senal: "); display.print(signal);
  
  display.setTextSize(2);
  display.setCursor(0,15);
  if(millis() - lastBeat > 2000) {
    display.print("Buscando..");
    bpm = 0;
  } else {
    display.print("BPM: ");
    display.print(bpm);
  }

  display.setTextSize(1);
  display.setCursor(0,50);
  if(bpm > 0) display.print("LATIDO DETECTADO <3");
  else display.print("Pon gel y busca");

  // barrita de señal
  int bar = map(signal, 0, 4095, 0, 128);
  display.fillRect(0, 60, bar, 4, SSD1306_WHITE);
  
  display.display();
  delay(20);
}
