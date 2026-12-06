#include <stdio.h>
#include <stdlib.h>
#include "telemetry.h"

static float hiz = 0.0f;
static int batarya = 0;
static float motor_sicakligi = ORTAM_SICAKLIK;
static float batarya_sicakligi = ORTAM_SICAKLIK;
static int aktif = 1;

static float hizlanma_kayitlari[MAX_KAYIT];
static float yavaslama_kayitlari[MAX_KAYIT];
static float rejen_kayitlari[MAX_KAYIT];

static int hizlanma_sayaci = 0;
static int yavaslama_sayaci = 0;
static int rejen_sayaci = 0;

static float rastgele_ivme(int min_ondalik, int max_ondalik) {
    int aralik = max_ondalik - min_ondalik + 1;
    int secilen = (rand() % aralik) + min_ondalik;
    return secilen / 10.0f;
}

static void termal_sinirlari_kontrol_et(void) {
    if (motor_sicakligi < ORTAM_SICAKLIK) {
        motor_sicakligi = ORTAM_SICAKLIK;
    }
    if (batarya_sicakligi < ORTAM_SICAKLIK) {
        batarya_sicakligi = ORTAM_SICAKLIK;
    }
    if (motor_sicakligi > KRITIK_MOTOR_SICAKLIK || batarya_sicakligi > KRITIK_BATARYA_SICAKLIK) {
        printf("\n[KRITIK HATA: Asiri Isinma!] Motor: %.1f C, Batarya: %.1f C\n", motor_sicakligi, batarya_sicakligi);
        aktif = 0;
    }
}

static float ortalama_hesapla(const float dizi[], int adet) {
    if (adet <= 0) {
        return 0.0f;
    }
    float toplam = 0.0f;
    int i;
    for (i = 0; i < adet; i++) {
        toplam += dizi[i];
    }
    return toplam / adet;
}

void sistemi_kur(float baslangic_sicaklik, int baslangic_sarj) {
    hiz = 0.0f;
    batarya = baslangic_sarj;
    motor_sicakligi = baslangic_sicaklik;
    batarya_sicakligi = baslangic_sicaklik;
    aktif = 1;
    hizlanma_sayaci = 0;
    yavaslama_sayaci = 0;
    rejen_sayaci = 0;
    termal_sinirlari_kontrol_et();
}

void gaza_bas(void) {
    if (!aktif) {
        return;
    }
    if (batarya <= 1) {
        printf("[UYARI] Batarya Tukendi! Arac hareket ettirilmedi.\n");
        return;
    }

    float artis = rastgele_ivme(20, 100); // 2.0 - 10.0 km/s (0.1 adim)
    hiz += artis;
    if (hiz > MAX_HIZ) {
        hiz = MAX_HIZ;
    }

    if (hizlanma_sayaci < MAX_KAYIT) {
        hizlanma_kayitlari[hizlanma_sayaci] = artis;
        hizlanma_sayaci++;
    } else {
        printf("[BILGI] Hizlanma kayit kapasitesi (%d) doldu, yeni kayit eklenmedi.\n", MAX_KAYIT);
    }

    batarya -= 2;
    if (batarya < 1) {
        batarya = 1;
    }

    motor_sicakligi += 5.0f;
    batarya_sicakligi += 2.0f;

    printf("[BILGI] Gaza basildi. Arac %.1f km/s hizlandi. Motor: %.1f C, Batarya: %.1f C\n",
           artis, motor_sicakligi, batarya_sicakligi);

    termal_sinirlari_kontrol_et();
}

void frene_bas(void) {
    if (!aktif) {
        return;
    }
    if (hiz <= 0.0f) {
        printf("[UYARI] Arac zaten duruyor (0.0 km/s), frene basma etkisi olusmadi.\n");
        return;
    }

    float dusus = rastgele_ivme(50, 150); // 5.0 - 15.0 km/s (0.1 adim)
    if (dusus > hiz) {
        dusus = hiz;
    }
    hiz -= dusus;
    if (hiz < 0.0f) {
        hiz = 0.0f;
    }

    if (yavaslama_sayaci < MAX_KAYIT) {
        yavaslama_kayitlari[yavaslama_sayaci] = dusus;
        yavaslama_sayaci++;
    } else {
        printf("[BILGI] Yavaslama kayit kapasitesi (%d) doldu, yeni kayit eklenmedi.\n", MAX_KAYIT);
    }

    motor_sicakligi -= 3.0f;
    batarya_sicakligi -= 1.0f;

    printf("[BILGI] Frene basildi. Arac %.1f km/s yavasladi. Motor: %.1f C, Batarya: %.1f C\n",
           dusus, motor_sicakligi, batarya_sicakligi);

    termal_sinirlari_kontrol_et();
}

void rejen_fren(void) {
    if (!aktif) {
        return;
    }
    if (hiz <= 0.0f) {
        printf("[UYARI] Arac duruyor (0.0 km/s), rejeneratif frenleme yapilamadi.\n");
        return;
    }

    float dusus = rastgele_ivme(20, 100); // 2.0 - 10.0 km/s (0.1 adim)
    if (dusus > hiz) {
        dusus = hiz;
    }
    hiz -= dusus;
    if (hiz < 0.0f) {
        hiz = 0.0f;
    }

    if (rejen_sayaci < MAX_KAYIT) {
        rejen_kayitlari[rejen_sayaci] = dusus;
        rejen_sayaci++;
    } else {
        printf("[BILGI] Rejeneratif fren kayit kapasitesi (%d) doldu, yeni kayit eklenmedi.\n", MAX_KAYIT);
    }

    batarya += 1;
    if (batarya > 100) {
        batarya = 100;
    }

    motor_sicakligi -= 2.0f;
    batarya_sicakligi += 1.0f;

    printf("[BILGI] Rejeneratif fren devrede. Arac %.1f km/s yavasladi. Batarya sarj oluyor.\n", dusus);

    termal_sinirlari_kontrol_et();
}

void telemetri_ve_istatistik_yazdir(void) {
    printf("\n--- ANLIK TELEMETRI ---\n");
    printf("Guncel Hiz: %.1f km/s\n", hiz);
    printf("Batarya: %%%d\n", batarya);
    printf("Motor Sicakligi: %.1f C\n", motor_sicakligi);
    printf("Batarya Sicakligi: %.1f C\n", batarya_sicakligi);

    printf("\n--- SURUS ISTATISTIKLERI ---\n");
    printf("Gaza Basma Sayisi: %d (Ortalama Artis: %.2f km/s)\n",
           hizlanma_sayaci, ortalama_hesapla(hizlanma_kayitlari, hizlanma_sayaci));
    printf("Frene Basma Sayisi: %d (Ortalama Dusus: %.2f km/s)\n",
           yavaslama_sayaci, ortalama_hesapla(yavaslama_kayitlari, yavaslama_sayaci));
    printf("Rejeneratif Frenleme Sayisi: %d (Ortalama Dusus: %.2f km/s)\n",
           rejen_sayaci, ortalama_hesapla(rejen_kayitlari, rejen_sayaci));
}

void sistemi_kapat(void) {
    printf("\n[BILGI] Sistem kapatiliyor... Son Surus Istatistikleri:\n");
    telemetri_ve_istatistik_yazdir();
    printf("[BILGI] Motor guvenli bir sekilde kapatildi. Iyi gunler!\n");
    aktif = 0;
}

int sistem_calisiyor_mu(void) {
    return aktif;
}