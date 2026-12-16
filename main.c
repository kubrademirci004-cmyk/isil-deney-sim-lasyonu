#include <stdio.h>
#include <stdlib.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0

void tamponTemizle(void);
void metinOku(const char *mesaj, char *hedef, int boyut);
double sayiOku(const char *mesaj);
double pozitifSayiOku(const char *mesaj);
int tamSayiOku(const char *mesaj);
void menuyuYazdir(void);
void tutanakBasligi(const char *ad, const char *sicil, int deneyNo, const char *deneyAdi);
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);

void deneyIsiMiktari(const char *ad, const char *sicil,
                     const char *const *malzemeler, const double *c,
                     const double *m, const double *deltaT);
void deneySicaklikDegisimi(const char *ad, const char *sicil,
                           const char *const *malzemeler, const double *c,
                           const double *Q, const double *m);
void deneyKutleOlcumu(const char *ad, const char *sicil,
                      const char *const *malzemeler, const double *rho,
                      const double *V);
void deneyIsiSigasi(const char *ad, const char *sicil,
                    const char *const *malzemeler, const double *rho,
                    const double *c, const double *V);
void deneyBoycaUzama(const char *ad, const char *sicil,
                     const char *const *malzemeler, const double *alpha,
                     const double *L0, const double *deltaT);
void deneyHacimceGenlesme(const char *ad, const char *sicil,
                          const char *const *malzemeler, const double *alpha,
                          const double *V0, const double *deltaT);
void deneyIsiIletimi(const char *ad, const char *sicil,
                     const char *const *malzemeler, const double *k,
                     const double *A, const double *d,
                     const double *T1, const double *T2);
void deneyIsiticiSuresi(const char *ad, const char *sicil,
                        const char *const *malzemeler, const double *c,
                        const double *m, const double *deltaT, const double *P);
void deneyIsilDenge(const char *ad, const char *sicil,
                    const char *const *malzemeler, const double *c,
                    const double *m1, const double *T1,
                    const double *m2, const double *T2);

int main(void) {
    // 8 malzeme icin paralel diziler (0: Aluminyum ... 7: Cam)
    const char *malzemeler[MALZEME_SAYISI] = {
        "Alüminyum", "Bakır", "Demir", "Gümüş",
        "Altın", "Kurşun", "Titanyum", "Cam"
    };
    const double ozgulIsi[MALZEME_SAYISI] = {
        900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
    };
    const double ozkutle[MALZEME_SAYISI] = {
        2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0
    };
    const double uzamaKatsayisi[MALZEME_SAYISI] = {
        23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6
    };
    const double isiIletkenligi[MALZEME_SAYISI] = {
        237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
    };

    char muhendisAdi[100];
    char sicilNo[50];
    int secim = -1;
    int deneySayisi = 0;

    printf("==============================================\n");
    printf("  MALZEME LABORATUVARI ISIL DENEY SIMULASYONU\n");
    printf("==============================================\n");

    metinOku("Mühendis Adı Soyadı       : ", muhendisAdi, 100);
    metinOku("Laboratuvar Sicil Numarası: ", sicilNo, 50);

    while (1) {
        menuyuYazdir();
        secim = tamSayiOku("Deney seçiminiz (0-9): ");

        if (secim == 0) {
            printf("\n================ OTURUM OZETI ================\n");
            printf("Mühendis             : %s\n", muhendisAdi);
            printf("Sicil No             : %s\n", sicilNo);
            printf("Yapılan Deney Sayısı : %d\n", deneySayisi);
            printf("Program sonlandırıldı.\n");
            printf("==============================================\n");
            break;
        }

        if (secim < 0 || secim > 9) {
            printf("Uyarı: Geçersiz seçim (%d). Lütfen 0-9 arasında seçim yapınız.\n", secim);
            continue;
        }

        switch (secim) {
            case 1: {
                double m = pozitifSayiOku("Cismin kütlesi m (kg): ");
                double deltaT = sayiOku("Sıcaklık değişimi ΔT (°C): ");
                deneyIsiMiktari(muhendisAdi, sicilNo, malzemeler, ozgulIsi, &m, &deltaT);
                deneySayisi++;
                break;
            }
            case 2: {
                double Q = sayiOku("Cisme verilen ısı Q (J): ");
                double m = pozitifSayiOku("Cismin kütlesi m (kg): ");
                while (m == 0.0) {
                    printf("Uyarı: Kütle sıfır olamaz. Lütfen yeniden giriniz.\n");
                    m = pozitifSayiOku("Cismin kütlesi m (kg): ");
                }
                deneySicaklikDegisimi(muhendisAdi, sicilNo, malzemeler, ozgulIsi, &Q, &m);
                deneySayisi++;
                break;
            }
            case 3: {
                double V = pozitifSayiOku("Numunenin hacmi V (m³): ");
                deneyKutleOlcumu(muhendisAdi, sicilNo, malzemeler, ozkutle, &V);
                deneySayisi++;
                break;
            }
            case 4: {
                double V = pozitifSayiOku("Numunenin hacmi V (m³): ");
                deneyIsiSigasi(muhendisAdi, sicilNo, malzemeler, ozkutle, ozgulIsi, &V);
                deneySayisi++;
                break;
            }
            case 5: {
                double L0 = pozitifSayiOku("Çubuğun ilk boyu L₀ (m): ");
                double deltaT = sayiOku("Sıcaklık değişimi ΔT (°C): ");
                deneyBoycaUzama(muhendisAdi, sicilNo, malzemeler, uzamaKatsayisi, &L0, &deltaT);
                deneySayisi++;
                break;
            }
            case 6: {
                double V0 = pozitifSayiOku("Cismin ilk hacmi V₀ (m³): ");
                double deltaT = sayiOku("Sıcaklık değişimi ΔT (°C): ");
                deneyHacimceGenlesme(muhendisAdi, sicilNo, malzemeler, uzamaKatsayisi, &V0, &deltaT);
                deneySayisi++;
                break;
            }
            case 7: {
                double A = pozitifSayiOku("Levhanın alanı A (m²): ");
                double d = pozitifSayiOku("Levhanın kalınlığı d (m): ");
                while (d == 0.0) {
                    printf("Uyarı: Kalınlık sıfır olamaz. Lütfen yeniden giriniz.\n");
                    d = pozitifSayiOku("Levhanın kalınlığı d (m): ");
                }
                double T1 = sayiOku("Sıcak taraf sıcaklığı T₁ (°C): ");
                double T2 = sayiOku("Soğuk taraf sıcaklığı T₂ (°C): ");
                deneyIsiIletimi(muhendisAdi, sicilNo, malzemeler, isiIletkenligi, &A, &d, &T1, &T2);
                deneySayisi++;
                break;
            }
            case 8: {
                double m = pozitifSayiOku("Cismin kütlesi m (kg): ");
                double deltaT = sayiOku("İstenen sıcaklık artışı ΔT (°C): ");
                while (deltaT < 0.0) {
                    printf("Uyarı: Isıtıcı soğutma yapamaz, ΔT negatif olamaz. Yeniden giriniz.\n");
                    deltaT = sayiOku("İstenen sıcaklık artışı ΔT (°C): ");
                }
                double P = pozitifSayiOku("Isıtıcının gücü P (W): ");
                while (P == 0.0) {
                    printf("Uyarı: Güç sıfır olamaz. Lütfen yeniden giriniz.\n");
                    P = pozitifSayiOku("Isıtıcının gücü P (W): ");
                }
                deneyIsiticiSuresi(muhendisAdi, sicilNo, malzemeler, ozgulIsi, &m, &deltaT, &P);
                deneySayisi++;
                break;
            }
            case 9: {
                double m1 = pozitifSayiOku("Malzemenin kütlesi m₁ (kg): ");
                double m2 = pozitifSayiOku("Suyun kütlesi m₂ (kg): ");
                while (m1 == 0.0 && m2 == 0.0) {
                    printf("Uyarı: m₁ ve m₂ aynı anda sıfır olamaz. İki değeri yeniden giriniz.\n");
                    m1 = pozitifSayiOku("Malzemenin kütlesi m₁ (kg): ");
                    m2 = pozitifSayiOku("Suyun kütlesi m₂ (kg): ");
                }
                double T1 = sayiOku("Malzemenin sıcaklığı T₁ (°C): ");
                double T2 = sayiOku("Suyun sıcaklığı T₂ (°C): ");
                deneyIsilDenge(muhendisAdi, sicilNo, malzemeler, ozgulIsi, &m1, &T1, &m2, &T2);
                deneySayisi++;
                break;
            }
            default:
                break;
        }
    }

    return 0;
}

// scanf sonrasi giris tamponunda kalan karakterleri temizler
void tamponTemizle(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void metinOku(const char *mesaj, char *hedef, int boyut) {
    while (1) {
        printf("%s", mesaj);
        if (fgets(hedef, boyut, stdin) == NULL) {
            *hedef = '\0';
            return;
        }
        char *p = hedef;
        while (*p != '\0') {
            if (*p == '\n' || *p == '\r') {
                *p = '\0';
                break;
            }
            p++;
        }
        if (*hedef != '\0') {
            return;
        }
        printf("Uyarı: Bu alan boş bırakılamaz, tekrar giriniz.\n");
    }
}

double sayiOku(const char *mesaj) {
    double deger;
    printf("%s", mesaj);
    while (scanf("%lf", &deger) != 1) {
        tamponTemizle();
        printf("Uyarı: Hatalı giriş! Lütfen sayısal bir değer giriniz: ");
    }
    tamponTemizle();
    return deger;
}

// Negatif olamayan girdileri ternary operatoru ile mutlak degere cevirir
double pozitifSayiOku(const char *mesaj) {
    double deger = sayiOku(mesaj);
    double sonuc = (deger < 0.0) ? -deger : deger;
    printf("%s", (deger < 0.0) ? "Uyarı: Negatif değer girildi, mutlak değeri alındı.\n" : "");
    return sonuc;
}

int tamSayiOku(const char *mesaj) {
    int deger;
    printf("%s", mesaj);
    while (scanf("%d", &deger) != 1) {
        tamponTemizle();
        printf("Uyarı: Hatalı giriş! Lütfen 0-9 arasında bir tam sayı giriniz: ");
    }
    tamponTemizle();
    return deger;
}

void menuyuYazdir(void) {
    printf("\n---------------- DENEY MENÜSÜ ----------------\n");
    printf("1. Isı Miktarı Deneyi\n");
    printf("2. Sıcaklık Değişimi Deneyi\n");
    printf("3. Kütle Ölçüm Deneyi\n");
    printf("4. Isı Sığası Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genleşme Deneyi\n");
    printf("7. Isı İletimi Deneyi\n");
    printf("8. Isıtıcı Süresi Deneyi\n");
    printf("9. Isıl Denge (Kalorimetre) Deneyi\n");
    printf("0. Çıkış\n");
    printf("----------------------------------------------\n");
}

void tutanakBasligi(const char *ad, const char *sicil, int deneyNo, const char *deneyAdi) {
    printf("\n========== DENEY TUTANAĞI ==========\n");
    printf("Mühendis : %s\n", ad);
    printf("Sicil No : %s\n", sicil);
    printf("Deney %d  : %s\n", deneyNo, deneyAdi);
}

// Isaretli karsilastirma yapar; esitlikte kucuk indis korunur
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

void deneyIsiMiktari(const char *ad, const char *sicil,
                     const char *const *malzemeler, const double *c,
                     const double *m, const double *deltaT) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*m) * (*(c + i)) * (*deltaT);
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    tutanakBasligi(ad, sicil, 1, "Isı Miktarı");
    printf("Girdiler : m = %.2f kg, ΔT = %.2f °C\n", *m, *deltaT);
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-11s : Q = %10.2f J\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("------------------------------------\n");
    printf("En yüksek : %s (%.2f J)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f J)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*deltaT < 0.0) {
        printf("Yorum     : ΔT negatif olduğu için cisim ısı verdi.\n");
    } else if (*deltaT > 0.0) {
        printf("Yorum     : Sıcaklık arttığı için cisim ısı aldı.\n");
    } else {
        printf("Yorum     : Sıcaklık değişimi olmadığından ısı alışverişi yoktur.\n");
    }

    free(sonuclar);
    sonuclar = NULL;
}

void deneySicaklikDegisimi(const char *ad, const char *sicil,
                           const char *const *malzemeler, const double *c,
                           const double *Q, const double *m) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*Q) / ((*m) * (*(c + i)));
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    tutanakBasligi(ad, sicil, 2, "Sıcaklık Değişimi");
    printf("Girdiler : Q = %.2f J, m = %.2f kg\n", *Q, *m);
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-11s : ΔT = %9.2f °C\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("------------------------------------\n");
    printf("En yüksek : %s (%.2f °C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f °C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*Q > 0.0) {
        printf("Yorum     : Aynı kütle ve ısıda özgül ısısı en küçük olan %s en çok ısındı.\n",
               *(malzemeler + maxIndis));
    } else if (*Q < 0.0) {
        printf("Yorum     : Cisimden ısı çekildiği için sıcaklıklar düştü (ΔT < 0).\n");
    } else {
        printf("Yorum     : Isı alışverişi olmadığından sıcaklık değişmedi.\n");
    }

    free(sonuclar);
    sonuclar = NULL;
}

void deneyKutleOlcumu(const char *ad, const char *sicil,
                      const char *const *malzemeler, const double *rho,
                      const double *V) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(rho + i)) * (*V);
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    tutanakBasligi(ad, sicil, 3, "Kütle Ölçümü");
    printf("Girdiler : V = %.4f m³\n", *V);
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-11s : m = %10.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("------------------------------------\n");
    printf("En yüksek : %s (%.2f kg)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f kg)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("Yorum     : Aynı hacimde özkütlesi en büyük olan %s en ağır malzemedir.\n",
           *(malzemeler + maxIndis));

    free(sonuclar);
    sonuclar = NULL;
}

void deneyIsiSigasi(const char *ad, const char *sicil,
                    const char *const *malzemeler, const double *rho,
                    const double *c, const double *V) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı!\n");
        return;
    }

    // Once ozkutleden kutle bulunur, sonra isi sigasi hesaplanir
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double kutle = (*(rho + i)) * (*V);
        *(sonuclar + i) = kutle * (*(c + i));
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    tutanakBasligi(ad, sicil, 4, "Isı Sığası");
    printf("Girdiler : V = %.4f m³\n", *V);
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-11s : C = %10.2f J/K\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("------------------------------------\n");
    printf("En yüksek : %s (%.2f J/K)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f J/K)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("Yorum     : Sıcaklığı 1 K artırmak için aynı hacimde en fazla ısı %s için gerekir.\n",
           *(malzemeler + maxIndis));

    free(sonuclar);
    sonuclar = NULL;
}

void deneyBoycaUzama(const char *ad, const char *sicil,
                     const char *const *malzemeler, const double *alpha,
                     const double *L0, const double *deltaT) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double deltaL_m = (*L0) * (*(alpha + i)) * (*deltaT);
        *(sonuclar + i) = deltaL_m * 1000.0; // mm
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    tutanakBasligi(ad, sicil, 5, "Boyca Uzama");
    printf("Girdiler : L₀ = %.2f m, ΔT = %.2f °C\n", *L0, *deltaT);
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double deltaL_mm = *(sonuclar + i);
        double L_son = (*L0) + (deltaL_mm / 1000.0);
        printf("%-11s : ΔL = %7.2f mm, L = %.6f m\n", *(malzemeler + i), deltaL_mm, L_son);
    }
    printf("------------------------------------\n");
    printf("En yüksek : %s (%.2f mm)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f mm)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*deltaT > 0.0) {
        printf("Yorum     : Sıcaklık artışı çubuklarda uzamaya yol açtı.\n");
    } else if (*deltaT < 0.0) {
        printf("Yorum     : Sıcaklık düşüşü çubuklarda kısalmaya (büzülmeye) yol açtı.\n");
    } else {
        printf("Yorum     : Sıcaklık değişmediği için boy değişimi olmadı.\n");
    }

    free(sonuclar);
    sonuclar = NULL;
}

void deneyHacimceGenlesme(const char *ad, const char *sicil,
                          const char *const *malzemeler, const double *alpha,
                          const double *V0, const double *deltaT) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double deltaV_m3 = (*V0) * (3.0 * (*(alpha + i))) * (*deltaT);
        *(sonuclar + i) = deltaV_m3 * 1e6; // m3 -> cm3
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    tutanakBasligi(ad, sicil, 6, "Hacimce Genleşme");
    printf("Girdiler : V₀ = %.4f m³, ΔT = %.2f °C\n", *V0, *deltaT);
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-11s : ΔV = %9.2f cm³\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("------------------------------------\n");
    printf("En yüksek : %s (%.2f cm³)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f cm³)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*deltaT > 0.0) {
        printf("Yorum     : İzotrop katılarda 3α katsayısıyla hacim artışı gerçekleşti.\n");
    } else if (*deltaT < 0.0) {
        printf("Yorum     : Sıcaklık düştüğü için hacimce büzülme gerçekleşti.\n");
    } else {
        printf("Yorum     : Sıcaklık değişimi olmadığı için hacim değişmedi.\n");
    }

    free(sonuclar);
    sonuclar = NULL;
}

void deneyIsiIletimi(const char *ad, const char *sicil,
                     const char *const *malzemeler, const double *k,
                     const double *A, const double *d,
                     const double *T1, const double *T2) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*(k + i)) * (*A) * ((*T1) - (*T2))) / (*d);
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    tutanakBasligi(ad, sicil, 7, "Isı İletimi");
    printf("Girdiler : A = %.2f m², d = %.4f m, T₁ = %.2f °C, T₂ = %.2f °C\n", *A, *d, *T1, *T2);
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-11s : P = %11.2f W\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("------------------------------------\n");
    printf("En yüksek : %s (%.2f W)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f W)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*T1 > *T2) {
        printf("Yorum     : Isı sıcak taraftan soğuk tarafa aktı; %s en iyi iletkendir.\n",
               *(malzemeler + maxIndis));
    } else if (*T1 < *T2) {
        printf("Yorum     : T₂ > T₁ olduğu için ısı akışı ters yöndedir (P < 0).\n");
    } else {
        printf("Yorum     : İki taraf aynı sıcaklıkta olduğundan ısı iletimi olmadı.\n");
    }

    free(sonuclar);
    sonuclar = NULL;
}

void deneyIsiticiSuresi(const char *ad, const char *sicil,
                        const char *const *malzemeler, const double *c,
                        const double *m, const double *deltaT, const double *P) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*m) * (*(c + i)) * (*deltaT)) / (*P);
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    tutanakBasligi(ad, sicil, 8, "Isıtıcı Süresi");
    printf("Girdiler : m = %.2f kg, ΔT = %.2f °C, P = %.2f W\n", *m, *deltaT, *P);
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double t = *(sonuclar + i);
        int dk = (int)(t / 60.0);
        double sn = t - (dk * 60.0);
        printf("%-11s : t = %8.2f s (%d dk : %05.2f sn)\n", *(malzemeler + i), t, dk, sn);
    }
    printf("------------------------------------\n");
    printf("En yüksek : %s (%.2f s)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f s)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("Yorum     : Özgül ısısı büyük olan %s en geç, %s en çabuk ısındı.\n",
           *(malzemeler + maxIndis), *(malzemeler + minIndis));

    free(sonuclar);
    sonuclar = NULL;
}

void deneyIsilDenge(const char *ad, const char *sicil,
                    const char *const *malzemeler, const double *c,
                    const double *m1, const double *T1,
                    const double *m2, const double *T2) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double pay = ((*m1) * (*(c + i)) * (*T1)) + ((*m2) * C_SU * (*T2));
        double payda = ((*m1) * (*(c + i))) + ((*m2) * C_SU);
        *(sonuclar + i) = pay / payda;
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    tutanakBasligi(ad, sicil, 9, "Isıl Denge (Kalorimetre)");
    printf("Girdiler : m₁ = %.2f kg, T₁ = %.2f °C, m₂ = %.2f kg, T₂ = %.2f °C\n",
           *m1, *T1, *m2, *T2);
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-11s : T_son = %7.2f °C\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("------------------------------------\n");
    printf("En yüksek : %s (%.2f °C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f °C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*T1 > *T2) {
        printf("Yorum     : Malzeme ısı verdi, su ısı aldı.\n");
    } else if (*T1 < *T2) {
        printf("Yorum     : Su ısı verdi, malzeme ısı aldı.\n");
    } else {
        printf("Yorum     : Isı alışverişi olmadı.\n");
    }

    free(sonuclar);
    sonuclar = NULL;
}
