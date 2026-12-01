#include <Wire.h>
#include <U8g2lib.h>

// PANTALLA OLED DE TU PLACA S3 - pines 8 y 9
U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0, 8, 9, U8X8_PIN_NONE);

// PIN DEL DOPPLER - tu cable blanco
#define DOPPLER_PIN 4 

int umbral = 800;
unsigned long ultimoLatido = 0;
int bpm = 0;
int latidos[5];
int indice = 0;

void setup() {
  Serial.begin(115200);
  u8g2.begin();
  u8g2.setFont(u8g2_font_ncenB08_tr);
  pinMode(DOPPLER_PIN, INPUT);
  Serial.println("Doppler listo");
}

void loop() {
  int valor = analogRead(DOPPLER_PIN);
  Serial.println(valor); // para que veas que si lee

  if (valor > umbral) {
    unsigned long ahora = millis();
    if (ahora - ultimoLatido > 300) { // anti-rebote 300ms
      long intervalo = ahora - ultimoLatido;
      ultimoLatido = ahora;
      
      if (intervalo > 300 && intervalo < 1000) {
        int bpmActual = 60000 / intervalo;
        if (bpmActual > 60 && bpmActual < 200) {
          bpm = bpmActual;
        }
      }
    }
  }

  u8g2.clearBuffer();
  u8g2.setCursor(0,15);
  u8g2.print("Fetal Doppler");
  u8g2.setCursor(0,35);
  if (bpm == 0) {
    u8g2.print("Buscando...");
  } else {
    u8g2.print("BPM: ");
    u8g2.print(bpm);
  }
  u8g2.setCursor(0,55);
  u8g2.print("Valor: ");
  u8g2.print(valor);
  u8g2.sendBuffer();

  delay(10);
}
