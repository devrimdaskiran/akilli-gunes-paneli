// Takip mantığı — donanımdan bağımsız, bilgisayarda da test edilir (bkz. test/)
#pragma once

struct Eksenler { float x, y, z; };          // servo açıları (derece)
struct Isik { int solUst, sagUst, solAlt, sagAlt; };  // 0-1023, büyük = daha aydınlık
enum Mod { TAKIP, KILITLI, KARANLIK };

// Servo sınırları ve başlangıç (park) konumu. Mekaniğe göre ayarla.
const float X_MIN = 15, X_MAX = 100;   // yukarı-aşağı eğim: 90 = panel tam yukarı bakar
const float Y_MIN = 50, Y_MAX = 130;   // yana yatma:       90 = düz
const float Z_MIN = 5,  Z_MAX = 175;   // tabanda dönüş:    0 = doğu, 90 = güney, 180 = batı
const Eksenler PARK = {45, 90, 20};    // gece doğuya dönüp sabahı bekler

const int   KARANLIK_ESIGI = 60;   // dört sensörün ortalaması bunun altındaysa gece
const float OLU_BANT = 0.03f;      // bundan küçük fark yok sayılır (titremeyi önler)
const float KAZANC = 12.0f;        // hata -> adım çarpanı
const float EN_BUYUK_ADIM = 2.0f;  // bir çevrimde en fazla kaç derece

inline float sinirla(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }

inline float adimHesapla(float hata) {
  if (hata < OLU_BANT && hata > -OLU_BANT) return 0;
  return sinirla(hata * KAZANC, -EN_BUYUK_ADIM, EN_BUYUK_ADIM);
}

inline float yaklas(float v, float hedef, float adim) {
  if (v < hedef) return v + adim > hedef ? hedef : v + adim;
  return v - adim < hedef ? hedef : v - adim;
}

inline Mod guncelle(Eksenler &e, const Isik &i) {
  const float toplam = (float)i.solUst + i.sagUst + i.solAlt + i.sagAlt;
  if (toplam / 4 < KARANLIK_ESIGI) {
    e.x = yaklas(e.x, PARK.x, 1); e.y = yaklas(e.y, PARK.y, 1); e.z = yaklas(e.z, PARK.z, 1);
    return KARANLIK;
  }
  // Toplama bölmek, hatayı havanın parlaklığından bağımsız yapar
  const float dikey = ((float)i.solUst + i.sagUst - i.solAlt - i.sagAlt) / toplam;
  const float yatay = ((float)i.sagUst + i.sagAlt - i.solUst - i.solAlt) / toplam;
  const float dx = adimHesapla(dikey);
  float dz = adimHesapla(yatay);

  e.x = sinirla(e.x + dx, X_MIN, X_MAX);

  // Yatayda önce taban (Z) döner. Z sınıra dayanırsa kalan işi yana yatma (Y) üstlenir.
  // Güneş geri dönerken önce Y düzelir, sonra Z hareket eder.
  const float yOfset = e.y - 90;
  if (yOfset * dz < 0) {
    const float yeni = yaklas(e.y, 90, dz < 0 ? -dz : dz);
    dz -= yeni - e.y;
    e.y = yeni;
  }
  const float istenen = e.z + dz;
  e.z = sinirla(istenen, Z_MIN, Z_MAX);
  e.y = sinirla(e.y + (istenen - e.z), Y_MIN, Y_MAX);

  return (dx == 0 && yatay < OLU_BANT && yatay > -OLU_BANT) ? KILITLI : TAKIP;
}
