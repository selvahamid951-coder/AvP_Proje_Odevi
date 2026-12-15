#include <stdio.h>
#include <stdlib.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0 // Suyun ozgul isisi (J/kg.K)

double mutlakDeger(double x) {
    return (x < 0) ? -x : x;
}

double* bellekAyir() {
    double *ptr = (double*)malloc(MALZEME_SAYISI * sizeof(double));
    if (ptr == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        exit(1);
    }
    return ptr;
}

void enBuyukEnKucukBul(const double *sonuclar, const char * const *malzemeler, const char *birim) {
    int maxIndis = 0;
    int minIndis = 0;

    for (int i = 1; i < MALZEME_SAYISI; i++) {
        if (*(sonuclar + i) > *(sonuclar + maxIndis)) {
            maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + minIndis)) {
            minIndis = i;
        }
    }

    printf("--------------------------------------------------\n");
    printf("En yuksek : %-10s (%.2f %s)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis), birim);
    printf("En dusuk  : %-10s (%.2f %s)\n", *(malzemeler + minIndis), *(sonuclar + minIndis), birim);
}

void baslikYazdir(const char *adSoyad, const char *sicilNo, const char *deneyAdi) {
    printf("\n=========== DENEY TUTANAGI ===========\n");
    printf("Muhendis : %s\n", adSoyad);
    printf("Sicil No : %s\n", sicilNo);
    printf("Deney    : %s\n", deneyAdi);
    printf("--------------------------------------\n");
}

void deney1_IsiMiktari(const char * const *malzemeler, const double *c, const char *ad, const char *sicil) {
    double m, dT;
    printf("Cismin kutlesini (kg) giriniz: ");
    scanf("%lf", &m);
    m = mutlakDeger(m);

    printf("Sicaklik degisimini (C) giriniz: ");
    scanf("%lf", &dT);

    double *sonuclar = bellekAyir();
    baslikYazdir(ad, sicil, "1. Isi Miktari Deneyi");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = m * (*(c + i)) * dT;
        printf("%-10s : Q = %10.2f J", *(malzemeler + i), *(sonuclar + i));
        if (dT < 0) {
            printf("  (Cisim isi verdi)");
        } else if (dT > 0) {
            printf("  (Cisim isi aldi)");
        }
        printf("\n");
    }

    enBuyukEnKucukBul(sonuclar, malzemeler, "J");
    free(sonuclar);
}

void deney2_SicaklikDegisimi(const char * const *malzemeler, const double *c, const char *ad, const char *sicil) {
    double Q, m;
    printf("Cisme verilen/alinan isiyi (J) giriniz: ");
    scanf("%lf", &Q);

    do {
        printf("Cismin kutlesini (kg) giriniz (0 olamaz): ");
        scanf("%lf", &m);
        m = mutlakDeger(m);
        if (m == 0) printf("Uyari: Kutle sifir olamaz! Tekrar giriniz.\n");
    } while (m == 0);

    double *sonuclar = bellekAyir();
    baslikYazdir(ad, sicil, "2. Sicaklik Degisimi Deneyi");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = Q / (m * (*(c + i)));
        printf("%-10s : dT = %8.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucukBul(sonuclar, malzemeler, "C");
    free(sonuclar);
}

void deney3_KutleOlcum(const char * const *malzemeler, const double *ro, const char *ad, const char *sicil) {
    double V;
    printf("Numunenin hacmini (m^3) giriniz: ");
    scanf("%lf", &V);
    V = mutlakDeger(V);

    double *sonuclar = bellekAyir();
    baslikYazdir(ad, sicil, "3. Kutle Olcum Deneyi");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(ro + i)) * V;
        printf("%-10s : m = %10.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucukBul(sonuclar, malzemeler, "kg");
    free(sonuclar);
}

void deney4_IsiSigasi(const char * const *malzemeler, const double *ro, const double *c, const char *ad, const char *sicil) {
    double V;
    printf("Numunenin hacmini (m^3) giriniz: ");
    scanf("%lf", &V);
    V = mutlakDeger(V);

    double *sonuclar = bellekAyir();
    baslikYazdir(ad, sicil, "4. Isi Sigasi Deneyi");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double m = (*(ro + i)) * V;
        *(sonuclar + i) = m * (*(c + i));
        printf("%-10s : C = %10.2f J/K\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucukBul(sonuclar, malzemeler, "J/K");
    free(sonuclar);
}

void deney5_BoycaUzama(const char * const *malzemeler, const double *alfa, const char *ad, const char *sicil) {
    double L0, dT;
    printf("Cubugun ilk boyunu (m) giriniz: ");
    scanf("%lf", &L0);
    L0 = mutlakDeger(L0);

    printf("Sicaklik degisimini (C) giriniz: ");
    scanf("%lf", &dT);

    double *sonuclar = bellekAyir();
    baslikYazdir(ad, sicil, "5. Boyca Uzama Deneyi");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double dL_metre = L0 * (*(alfa + i)) * dT;
        double L_son = L0 + dL_metre;
        *(sonuclar + i) = dL_metre * 1000.0;
        printf("%-10s : dL = %8.2f mm | L = %.6f m\n", *(malzemeler + i), *(sonuclar + i), L_son);
    }

    enBuyukEnKucukBul(sonuclar, malzemeler, "mm");
    free(sonuclar);
}

void deney6_HacimceGenlesme(const char * const *malzemeler, const double *alfa, const char *ad, const char *sicil) {
    double V0, dT;
    printf("Cismin ilk hacmini (m^3) giriniz: ");
    scanf("%lf", &V0);
    V0 = mutlakDeger(V0);

    printf("Sicaklik degisimini (C) giriniz: ");
    scanf("%lf", &dT);

    double *sonuclar = bellekAyir();
    baslikYazdir(ad, sicil, "6. Hacimce Genlesme Deneyi");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double dV_m3 = V0 * (3.0 * (*(alfa + i))) * dT;
        *(sonuclar + i) = dV_m3 * 1000000.0;
        printf("%-10s : dV = %10.2f cm^3\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucukBul(sonuclar, malzemeler, "cm^3");
    free(sonuclar);
}

void deney7_IsiIletimi(const char * const *malzemeler, const double *k, const char *ad, const char *sicil) {
    double A, d, T1, T2;
    printf("Levhanin yuzey alanini (m^2) giriniz: ");
    scanf("%lf", &A);
    A = mutlakDeger(A);

    do {
        printf("Levhanin kalinligini (m) giriniz (0 olamaz): ");
        scanf("%lf", &d);
        d = mutlakDeger(d);
        if (d == 0) printf("Uyari: Kalinlik sifir olamaz! Tekrar giriniz.\n");
    } while (d == 0);

    printf("Sicak tarafin sicakligini T1 (C) giriniz: ");
    scanf("%lf", &T1);
    printf("Soguk tarafin sicakligini T2 (C) giriniz: ");
    scanf("%lf", &T2);

    double *sonuclar = bellekAyir();
    baslikYazdir(ad, sicil, "7. Isi Iletimi Deneyi");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*(k + i)) * A * (T1 - T2)) / d;
        printf("%-10s : P = %10.2f W\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucukBul(sonuclar, malzemeler, "W");
    free(sonuclar);
}

void deney8_IsiticiSuresi(const char * const *malzemeler, const double *c, const char *ad, const char *sicil) {
    double m, dT, P;
    printf("Cismin kutlesini (kg) giriniz: ");
    scanf("%lf", &m);
    m = mutlakDeger(m);

    do {
        printf("Istenen sicaklik artisini dT (C) giriniz (Negatif olamaz): ");
        scanf("%lf", &dT);
        if (dT < 0) printf("Uyari: Isitici sogutma yapamaz, dT negatif olamaz!\n");
    } while (dT < 0);

    do {
        printf("Isitici gucunu P (W) giriniz (0 olamaz): ");
        scanf("%lf", &P);
        P = mutlakDeger(P);
        if (P == 0) printf("Uyari: Guc sifir olamaz!\n");
    } while (P == 0);

    double *sonuclar = bellekAyir();
    baslikYazdir(ad, sicil, "8. Isitici Suresi Deneyi");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double saniye = (m * (*(c + i)) * dT) / P;
        *(sonuclar + i) = saniye;
        int dakika = (int)(saniye / 60);
        int kalanSaniye = (int)saniye % 60;
        printf("%-10s : t = %8.2f s  (%d dk %d sn)\n", *(malzemeler + i), saniye, dakika, kalanSaniye);
    }

    enBuyukEnKucukBul(sonuclar, malzemeler, "s");
    free(sonuclar);
}

void deney9_IsilDenge(const char * const *malzemeler, const double *c, const char *ad, const char *sicil) {
    double m1, T1, m2, T2;
    do {
        printf("Malzeme kutlesini m1 (kg) giriniz: ");
        scanf("%lf", &m1);
        m1 = mutlakDeger(m1);

        printf("Suyun kutlesini m2 (kg) giriniz: ");
        scanf("%lf", &m2);
        m2 = mutlakDeger(m2);

        if (m1 + m2 == 0) printf("Uyari: Iki kutle ayni anda sifir olamaz!\n");
    } while (m1 + m2 == 0);

    printf("Malzemenin ilk sicakligini T1 (C) giriniz: ");
    scanf("%lf", &T1);
    printf("Suyun ilk sicakligini T2 (C) giriniz: ");
    scanf("%lf", &T2);

    double *sonuclar = bellekAyir();
    baslikYazdir(ad, sicil, "9. Isil Denge (Kalorimetre) Deneyi");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double pay = (m1 * (*(c + i)) * T1) + (m2 * C_SU * T2);
        double payda = (m1 * (*(c + i))) + (m2 * C_SU);
        *(sonuclar + i) = pay / payda;

        printf("%-10s : T_son = %7.2f C  -> ", *(malzemeler + i), *(sonuclar + i));
        if (T1 > T2) {
            printf("Malzeme isi verdi, su isi aldi.\n");
        } else if (T1 < T2) {
            printf("Malzeme isi aldi, su isi verdi.\n");
        } else {
            printf("Isi alisverisi olmadi.\n");
        }
    }

    enBuyukEnKucukBul(sonuclar, malzemeler, "C");
    free(sonuclar);
}

int main() {
    const char *malzemeler[MALZEME_SAYISI] = {
        "Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"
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

    char adSoyad[60];
    char sicilNo[30];
    int secim;
    int deneySayaci = 0;

    printf("Muhendis Ad Soyad giriniz: ");
    scanf(" %[^\n]", adSoyad);

    printf("Laboratuvar Sicil No giriniz: ");
    scanf(" %[^\n]", sicilNo);

    do {
        printf("\n================ DENEY MENUSU ================\n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("0. Cikis\n");
        printf("Seciminiz: ");

        if (scanf("%d", &secim) != 1) {
            while (getchar() != '\n');
            secim = -1;
        }

        switch (secim) {
            case 1: deney1_IsiMiktari(malzemeler, ozgulIsi, adSoyad, sicilNo); deneySayaci++; break;
            case 2: deney2_SicaklikDegisimi(malzemeler, ozgulIsi, adSoyad, sicilNo); deneySayaci++; break;
            case 3: deney3_KutleOlcum(malzemeler, ozkutle, adSoyad, sicilNo); deneySayaci++; break;
            case 4: deney4_IsiSigasi(malzemeler, ozkutle, ozgulIsi, adSoyad, sicilNo); deneySayaci++; break;
            case 5: deney5_BoycaUzama(malzemeler, uzamaKatsayisi, adSoyad, sicilNo); deneySayaci++; break;
            case 6: deney6_HacimceGenlesme(malzemeler, uzamaKatsayisi, adSoyad, sicilNo); deneySayaci++; break;
            case 7: deney7_IsiIletimi(malzemeler, isiIletkenligi, adSoyad, sicilNo); deneySayaci++; break;
            case 8: deney8_IsiticiSuresi(malzemeler, ozgulIsi, adSoyad, sicilNo); deneySayaci++; break;
            case 9: deney9_IsilDenge(malzemeler, ozgulIsi, adSoyad, sicilNo); deneySayaci++; break;
            case 0: printf("\nOturum Ozeti: Toplam %d adet deney gerceklestirildi. Program kapatiliyor...\n", deneySayaci); break;
            default: printf("Uyari: Gecersiz secim! Lutfen 0 ile 9 arasinda bir sayi giriniz.\n");
        }
    } while (secim != 0);

    return 0;
}
