// Akıllı Güneş Paneli Takip Sistemi — Arduino Uno, 4 LDR, 3 servo (X, Y, Z)
// Devrim Daşkıran — https://devrimdaskiran.github.io/
//
// Not: Lisedeki orijinal kod kayıp. Bu sürüm aynı donanım düzeni için 2026'da yeniden yazıldı.

#include <Servo.h>
#include "takip.h"

// LDR'ler: 5V — LDR — analog pin — 10k — GND (ışık artınca değer büyür)
const byte LDR_SOL_UST = A0, LDR_SAG_UST = A1, LDR_SOL_ALT = A2, LDR_SAG_ALT = A3;
const byte SERVO_X = 9, SERVO_Y = 10, SERVO_Z = 11;

// Servo ters yöne dönüyorsa ilgili satırı true yap
const bool TERS_X = false, TERS_Y = false, TERS_Z = false;

const unsigned long CEVRIM_MS = 40;
const unsigned long RAPOR_MS = 500;

Servo servoX, servoY, servoZ;
Eksenler eksen = PARK;

int ldrOku(byte pin) {
  long t = 0;
  for (byte k = 0; k < 8; k++) t += analogRead(pin);   // 8 ölçümün ortalaması
  return t / 8;
}

void yaz(Servo &s, float aci, bool ters) {
  const float a = ters ? 180 - aci : aci;
  s.writeMicroseconds(1000 + a * 1000.0 / 180.0);      // servon 0-180'i tam dönmüyorsa 544-2400 dene
}

void servolariYaz() {
  yaz(servoX, eksen.x, TERS_X);
  yaz(servoY, eksen.y, TERS_Y);
  yaz(servoZ, eksen.z, TERS_Z);
}

void setup() {
  Serial.begin(9600);
  servolariYaz();                 // bağlanmadan önce park konumunu yaz, ani hareketi azaltır
  servoX.attach(SERVO_X);
  servoY.attach(SERVO_Y);
  servoZ.attach(SERVO_Z);
  servolariYaz();
  delay(500);
}

void loop() {
  static unsigned long sonCevrim = 0, sonRapor = 0;
  const unsigned long simdi = millis();
  if (simdi - sonCevrim < CEVRIM_MS) return;
  sonCevrim = simdi;

  const Isik isik = { ldrOku(LDR_SOL_UST), ldrOku(LDR_SAG_UST), ldrOku(LDR_SOL_ALT), ldrOku(LDR_SAG_ALT) };
  const Mod mod = guncelle(eksen, isik);
  servolariYaz();

  if (simdi - sonRapor >= RAPOR_MS) {
    sonRapor = simdi;
    Serial.print(mod == KILITLI ? F("KILITLI  ") : mod == TAKIP ? F("TAKIP    ") : F("KARANLIK "));
    Serial.print(F("LDR ")); Serial.print(isik.solUst); Serial.print(' '); Serial.print(isik.sagUst);
    Serial.print(' '); Serial.print(isik.solAlt); Serial.print(' '); Serial.print(isik.sagAlt);
    Serial.print(F("  X ")); Serial.print(eksen.x, 1);
    Serial.print(F("  Y ")); Serial.print(eksen.y, 1);
    Serial.print(F("  Z ")); Serial.println(eksen.z, 1);
  }
}
