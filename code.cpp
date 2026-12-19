#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Pengaturan pin
#define THROTTLE 34
#define BUZZER 25

// Pengaturan OLED
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

// Variabel
int nilai;
float gas = 0;
float arus = 0;
float adcFilter = 0;

bool alarmAktif= false;

unsigned long waktu = 0;

// Membaca throttle
void bacaGas() {
  nilai = analogRead(THROTTLE);

  adcFilter += (nilai - adcFilter) * 0.2;

  gas = adcFilter * 100.0 / 4095.0;

  if (gas < 2) gas = 0;
  if (gas > 98) gas = 100;
}

// Menghitung arus
void hitungArus() {
  float target = gas * 30.0 / 100.0;

  if (gas == 0) {
    arus = 0;
  } else {
    arus += (target - arus) * 0.1;
  }
}

// Mengecek alarm
void cekAlarm() {
  if (arus > 25) {
    alarmAktif = true;
  }

  if (arus < 22) {
    alarmAktif = false;
  }
}

// Mengatur buzzer
void buzzerAlarm() {
  if (alarmAktif && millis() % 500 < 250) {
    tone(BUZZER, 2000);
  } else {
    noTone(BUZZER);
  }
}

// Menampilkan OLED
void tampilOLED() {
  oled.clearDisplay();
  oled.setTextColor(WHITE);

  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print("ECO-THROTTLE");

  oled.setTextSize(2);
  oled.setCursor(0, 15);
  oled.print(gas, 0);
  oled.print("%");

  oled.drawRect(0, 38, 128, 8, WHITE);
  oled.fillRect(2, 40, gas * 1.24, 4, WHITE);

  oled.setTextSize(1);
  oled.setCursor(0, 50);
  oled.print("Arus: ");
  oled.print(arus, 1);
  oled.print(" A");

  if (alarmAktif) {
    oled.setCursor(0, 58);
    oled.print("OVER CURRENT!");
  }

  oled.display();
}

// Pengaturan awal
void setup() {
  Serial.begin(115200);

  pinMode(THROTTLE, INPUT);
  pinMode(BUZZER, OUTPUT);

  analogReadResolution(12);

  Wire.begin(21, 22);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  oled.clearDisplay();
  oled.display();
}

// Program utama
void loop() {
  if (millis() - waktu >= 100) {
    waktu = millis();

    bacaGas();
    hitungArus();
    cekAlarm();
    buzzerAlarm();
    tampilOLED();
  }
}