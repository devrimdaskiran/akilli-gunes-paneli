// Sanal güneşle kapalı çevrim test: g++ -std=c++11 -Wall -Wextra -o /tmp/t test/test_takip.cpp && /tmp/t
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include "../gunes_takip/takip.h"

struct V { double e, s, u; };  // doğu, güney, yukarı
static double nokta(V a, V b) { return a.e * b.e + a.s * b.s + a.u * b.u; }
static V topla(V a, double k, V b, double m) { return {a.e * k + b.e * m, a.s * k + b.s * m, a.u * k + b.u * m}; }
static const double RAD = 3.14159265358979 / 180;
static V yon(double az, double el) { return {cos(az * RAD) * cos(el * RAD), sin(az * RAD) * cos(el * RAD), sin(el * RAD)}; }

struct Panel { V n, sag, ust; };
static Panel panel(Eksenler e) {
  V n = yon(e.z, e.x), r = {-sin(e.z * RAD), cos(e.z * RAD), 0};
  V u = {-cos(e.z * RAD) * sin(e.x * RAD), -sin(e.z * RAD) * sin(e.x * RAD), cos(e.x * RAD)};
  double y = (e.y - 90) * RAD;
  return {topla(n, cos(y), r, sin(y)), topla(r, cos(y), n, -sin(y)), u};
}
static double sapma(Eksenler e, V g) { return acos(fmin(1, nokta(panel(e).n, g))) / RAD; }
// Aradaki artı biçimli gölgelik: güneş hangi yandaysa o yandaki LDR daha çok ışık alır
static Isik olc(Eksenler e, V g, double parlak) {
  Panel p = panel(e);
  double a = nokta(g, p.sag), b = nokta(g, p.ust), o = 0.55 + 0.45 * fmax(0, nokta(g, p.n));
  auto f = [&](double h, double v) { return (int)fmax(0, fmin(1023, parlak * o * (1 + 0.6 * (h * a + v * b)) + rand() % 7 - 3)); };
  return {f(-1, 1), f(1, 1), f(-1, -1), f(1, -1)};
}
static int hata = 0;
static void bekle(bool k, const char *ad, double d) { printf("%s %-46s %.2f\n", k ? "GECTI" : "KALDI", ad, d); if (!k) hata = 1; }

int main(int argc, char **) {
  const bool csv = argc > 1;
  Eksenler e = PARK;
  if (csv) printf("saat,gunes_az,gunes_el,x,y,z,sapma\n");
  for (int i = 0; i < 400; i++) guncelle(e, olc(e, yon(8, 18), 600));
  double enBuyuk = 0;
  for (int i = 0; i <= 6000; i++) {      // bir gün: doğudan batıya
    double t = i / 6000.0, az = 8 + 164 * t, el = 18 + 47 * sin(t * 180 * RAD);
    guncelle(e, olc(e, yon(az, el), 600));
    double s = sapma(e, yon(az, el)); enBuyuk = fmax(enBuyuk, s);
    if (csv && i % 60 == 0) printf("%.2f,%.1f,%.1f,%.1f,%.1f,%.1f,%.2f\n", 7 + 10 * t, az, el, e.x, e.y, e.z, s);
  }
  if (csv) return 0;
  bekle(enBuyuk < 6, "Gun boyu en buyuk sapma (derece)", enBuyuk);
  for (double p : {150.0, 400.0, 750.0}) {
    Eksenler a = PARK; V g = yon(120, 50);
    for (int i = 0; i < 600; i++) guncelle(a, olc(a, g, p));
    bekle(sapma(a, g) < 6, "Farkli parlaklikta kilitlenme (derece)", sapma(a, g));
  }
  Eksenler b = {30, 90, 170}; V g = yon(200, 30);   // Z sınırının ötesi
  for (int i = 0; i < 600; i++) guncelle(b, olc(b, g, 600));
  bekle(b.z == Z_MAX && b.y > 100, "Z sinirda, Y devrede (Y acisi)", b.y);
  bekle(sapma(b, g) < 8, "Z sinirinin otesinde sapma (derece)", sapma(b, g));
  g = yon(90, 40);
  for (int i = 0; i < 800; i++) guncelle(b, olc(b, g, 600));
  bekle(fabs(b.y - 90) < 1, "Gunes donunce Y tekrar duz (Y acisi)", b.y);
  bekle(sapma(b, g) < 6, "Donuste sapma (derece)", sapma(b, g));
  Mod m = TAKIP;
  for (int i = 0; i < 300; i++) m = guncelle(b, Isik{5, 6, 4, 5});
  bekle(m == KARANLIK && b.x == PARK.x && b.y == PARK.y && b.z == PARK.z, "Gece park konumu (Z acisi)", b.z);
  Eksenler s = PARK; bool ic = true;
  for (int i = 0; i < 20000; i++) { guncelle(s, Isik{rand() % 1024, rand() % 1024, rand() % 1024, rand() % 1024}); ic = ic && s.x >= X_MIN && s.x <= X_MAX && s.y >= Y_MIN && s.y <= Y_MAX && s.z >= Z_MIN && s.z <= Z_MAX; }
  bekle(ic, "Rastgele girdide servo sinirlari asilmiyor", 0);
  return hata;
}
