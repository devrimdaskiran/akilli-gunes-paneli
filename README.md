# Akıllı Güneş Paneli Takip Sistemi

🌐 **Proje sayfası:** https://devrimdaskiran.github.io/projeler/akilli-gunes-takip-paneli/ · **Geliştirici:** [Devrim Daşkıran](https://devrimdaskiran.github.io/)

[![Tanıtım videosunu YouTube'da izle](docs/video/youtube-kapak.jpg)](https://youtu.be/coYgVs55yGs)

▶️ **Video:** https://youtu.be/coYgVs55yGs ("Akıllı Güneş Paneli", Mustafa Kartal'ın YouTube kanalı)

Güneşi dört ışık sensörüyle bulan ve paneli üç servoyla ona çeviren sistem. 2022'de lisede yapıldı ve "Işığı Takip Eden Robotik Kol" adıyla TÜBİTAK 4006 Bilim Fuarı'nda sergilendi. TEKNOFEST başvurusunda da kullanıldı.

![Proje bilim fuarında](docs/foto/bilim-fuari-2022.jpg)

*Ayvaz Burçkan ÇPAL, 9. Dönem TÜBİTAK 4006 Bilim Fuarı. Fotoğraf: [okulun Instagram hesabı](https://www.instagram.com/p/CaRMVxZNX17/), 22 Şubat 2022.*

## Ekip

| | |
| --- | --- |
| **Öğrenciler** | Devrim Daşkıran, Ramazan Aka, Ahmet Çoban |
| **Danışman öğretmen** | Mustafa Kartal |
| **Okul** | Ayvaz Burçkan Çok Programlı Anadolu Lisesi, Gaziantep |

## Orijinal proje (2022)

Fuar panosunda yazanlara göre:

- Hareket için, açısal olarak kontrol edilebildiği için **servo motor** seçildi.
- Gövde **3B yazıcıda** basıldı, ardından taban ve motorlar monte edildi. Fotoğrafta tabanı döndüren 3B baskı dişliler görünüyor.
- Sistemi **Arduino Uno** kontrol ediyordu. Elle kontrol için bir **kumanda** da eklendi.
- **Malzemeler:** Arduino Uno, ayarlı doğru akım güç kaynağı, breadboard, servo motor, LDR, güneş paneli, direnç, 3B baskı gövde, jumper kablolar, somun ve cıvatalar.
- **Sonuç:** Panelin güneşe yönelmesi verimi artırıyor.
- **Öneri:** Kolun daha hassas hareket etmesi için geliştirme yapılmalı.

![Panel ve dişli taban](docs/foto/panel-yakin.jpg)

> **Bu depo hakkında:** Lisedeki orijinal kod kayıp. Buradaki yazılım ve şemalar, aynı donanım düzeni (Arduino Uno, 4 LDR, 3 servo) için 2026'da yeniden hazırlandı. Pin numaraları, açı sınırları ve eşikler bu sürüme aittir. Kod Uno için derlendi ve simülasyonda test edildi, orijinal panel üzerinde denenmedi. 2022'deki kumanda bu sürümde yok.

## Nasıl çalışıyor?

![Panelin güneşi izlemesi, animasyon](docs/video/simulasyon.gif)

*Basitleştirilmiş animasyon, gerçek görüntü değil. Kendin denemek için: [proje sayfasındaki simülasyon](https://devrimdaskiran.github.io/projeler/akilli-gunes-takip-paneli/)*

![Takip mantığı](docs/img/takip-mantigi.png)

Dört LDR'nin arasında artı biçimli bir gölgelik var. Panel güneşe tam bakmıyorsa gölge bazı sensörlerin üstüne düşer ve değerler farklılaşır.

| Eksen | Görevi | Neye göre hareket eder |
| --- | --- | --- |
| **X** | Yukarı-aşağı eğim | Üst iki sensör ile alt iki sensörün farkı |
| **Z** | Tabanda sağa-sola dönüş | Sağ iki sensör ile sol iki sensörün farkı |
| **Y** | Yana yatma | Z servosu sınırına dayanınca kalan açıyı tamamlar |

- **Parlaklıktan etkilenmez:** Fark, toplam ışığa bölünür. Bulutlu havada da güneşli havada da aynı davranır.
- **Titremez:** %3'ün altındaki farklar yok sayılır.
- **Gece:** Dört sensör de karanlıksa panel doğuya döner ve sabahı bekler.

## Malzemeler

| Parça | Adet |
| --- | --- |
| Arduino Uno | 1 |
| LDR (ışık sensörü) | 4 |
| 10 kΩ direnç | 4 |
| Servo motor | 3 |
| Harici 5 V kaynak (servolar için) | 1 |

## Bağlantı

![Bağlantı şeması](docs/img/baglanti-semasi.png)

| Uno | Bağlantı |
| --- | --- |
| A0 | LDR sol üst |
| A1 | LDR sağ üst |
| A2 | LDR sol alt |
| A3 | LDR sağ alt |
| D9 | X servosu |
| D10 | Y servosu |
| D11 | Z servosu |

Sağ ve sol, panelin arkasında durup güneşe baktığındaki yönlerdir.

⚠️ Servoları Arduino'nun 5V pininden besleme. Üç servo birlikte kartın verebileceğinden fazla akım çeker. Harici kaynağın GND'sini Arduino'nun GND'sine bağla.

## Kurulum

1. `gunes_takip/gunes_takip.ino` dosyasını Arduino IDE ile aç. `takip.h` aynı klasörde kalmalı.
2. Kart olarak **Arduino Uno**'yu seç ve yükle. `Servo` kütüphanesi gerekir.
3. Panel takılmadan önce servoların yönünü dene. Işıktan kaçan eksen varsa `TERS_X`, `TERS_Y` veya `TERS_Z` değerini `true` yap.
4. Taban dişliyle dönüyorsa panel, servodan farklı bir açıyla döner. `Z_MIN` ve `Z_MAX` servo açısıdır; dişli oranına göre ayarla.
5. Mekaniğin izin verdiği açıları `takip.h` içindeki `X_MIN`, `X_MAX` ve benzeri sınırlara yaz.
6. Seri monitörü 9600 baud ile aç; sensör değerleri ve üç eksenin açısı görünür.

## Test

Takip mantığı (`takip.h`) Arduino olmadan, bilgisayarda sanal bir güneşle test edilir:

```bash
g++ -std=c++11 -o t test/test_takip.cpp && ./t
```

![Simülasyon sonucu](docs/img/simulasyon.png)

Simülasyonda panel, doğudan batıya bir gün boyunca güneşi en fazla 3,9° sapmayla izledi. Bu değer gerçek ölçüm değil, idealleştirilmiş sensör modeliyle elde edilen sonuçtur.

## Dosyalar

```
gunes_takip/   Arduino kodu (gunes_takip.ino) ve takip mantığı (takip.h)
test/          Sanal güneş testi
docs/foto/     2022 bilim fuarı fotoğrafları
docs/video/    Video kapağı ve animasyon
docs/img/      Şemalar ve simülasyon grafiği
```
