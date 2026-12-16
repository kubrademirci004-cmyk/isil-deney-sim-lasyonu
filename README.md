# Malzeme Laboratuvarı Isıl Deney Simülasyonu

 Bu proje ,BTÜ Bilgisayar Mühendisliği Algoritmalar ve Programlama dersi için iki kişi olarak C diliyle geliştirdiğimiz konsol tabanlı ısıl deney simülasyonudur.
 
## Özellikler

- Program açılışında mühendis adı ve laboratuvar sicil numarası alınır, her deney tutanağına eklenir.
- 8 malzeme (`Alüminyum`, `Bakır`, `Demir`, `Gümüş`, `Altın`, `Kurşun`, `Titanyum`, `Cam`) paralel dizilerde tutulur (`struct` kullanılmaz).
- Tüm dizi erişimleri köşeli parantez kullanılmadan pointer aritmetiği (`*(dizi + i)`) ile yapılır.
- Her deneyde 8 elemanlı sonuç dizisi `malloc` ile ayrılır, `NULL` kontrolü yapılır ve yazdırma sonrası `free` ile serbest bırakılır.
- En yüksek ve en düşük sonuçlar tek ortak `enBuyukEnKucuk` fonksiyonuyla (işaretli karşılaştırma, eşitlikte küçük indis kuralıyla) belirlenir.
- Negatif olamayan girdiler (`m`, `V`, `L₀`, `V₀`, `A`, `d`, `P`) yalnızca ternary operatör (`?:`) ile mutlak değere çevrilir.
- Sıfıra bölme, negatif sıcaklık artışı (Deney 8) ve menü dışı/hatalı girişlerde program çökmeden uyarı verip girdiyi tekrar ister.

## Malzeme Verileri

| İndis | Malzeme | Özgül Isı `c` (J/kg·K) | Özkütle `ρ` (kg/m³) | Uzama Katsayısı `α` (1/K) | Isı İletkenliği `k` (W/m·K) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0 | Alüminyum | 900 | 2700 | 23 × 10⁻⁶ | 237 |
| 1 | Bakır | 385 | 8960 | 17 × 10⁻⁶ | 401 |
| 2 | Demir | 450 | 7870 | 12 × 10⁻⁶ | 80 |
| 3 | Gümüş | 235 | 10490 | 19 × 10⁻⁶ | 429 |
| 4 | Altın | 129 | 19300 | 14 × 10⁻⁶ | 318 |
| 5 | Kurşun | 128 | 11340 | 29 × 10⁻⁶ | 35 |
| 6 | Titanyum | 523 | 4510 | 8.6 × 10⁻⁶ | 22 |
| 7 | Cam | 840 | 2500 | 9 × 10⁻⁶ | 1.0 |

*Suyun özgül ısısı `C_SU = 4186.0` J/kg·K olarak sabit tanımlanmıştır.*

## Simülasyondaki Deneyler

1. **Isı Miktarı Deneyi:** `Q = m · c · ΔT` (J)
2. **Sıcaklık Değişimi Deneyi:** `ΔT = Q / (m · c)` (°C)
3. **Kütle Ölçüm Deneyi:** `m = ρ · V` (kg)
4. **Isı Sığası Deneyi:** `C = ρ · V · c` (J/K)
5. **Boyca Uzama Deneyi:** `ΔL = L₀ · α · ΔT` (mm) ve `L = L₀ + ΔL` (m)
6. **Hacimce Genleşme Deneyi:** `ΔV = V₀ · 3α · ΔT` (cm³)
7. **Isı İletimi Deneyi:** `P = k · A · (T₁ - T₂) / d` (W)
8. **Isıtıcı Süresi Deneyi:** `t = (m · c · ΔT) / P` (s ve dk:sn)
9. **Isıl Denge (Kalorimetre) Deneyi:** `T_son = (m₁·c·T₁ + m₂·c_su·T₂) / (m₁·c + m₂·c_su)` (°C)

## Derleme ve Çalıştırma

GCC derleyicisi ile doğrudan derlemek için:

```bash
gcc -Wall -Wextra -std=c11 main.c -o lab_sim
./lab_sim
```

Veya `Makefile` kullanarak:

```bash
make
./lab_sim
```

## Örnek Çıktı

```text
========== DENEY TUTANAĞI ==========
Mühendis : Kübra Demirci
Sicil No : 2436085901744033
Deney 1  : Isı Miktarı
Girdiler : m = 3.00 kg, ΔT = 14.00 °C
------------------------------------
Alüminyum  : Q =   37800.00 J
Bakır      : Q =   16170.00 J
Demir       : Q =   18900.00 J
Gümüş    : Q =    9870.00 J
Altın      : Q =    5418.00 J
Kurşun     : Q =    5376.00 J
Titanyum    : Q =   21966.00 J
Cam         : Q =   35280.00 J
------------------------------------
En yüksek : Alüminyum (37800.00 J)
En düşük  : Kurşun (5376.00 J)
Yorum     : Sıcaklık arttığı için cisim ısı aldı.

```

## Dosya Yapısı

- `main.c` : Tüm deney fonksiyonları, girdi doğrulama ve ana menü döngüsü.
- `Makefile` : Standart ve bellek denetimli derleme kuralları.
- `README.md` : Proje açıklaması ve kullanım talimatları.

## Hazırlayanlar 

- **1. Üye:** Kübra Demirci(`24360859017`)
- **2. Üye:** Sümeyra İlhan (`24360859085`)

