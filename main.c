#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "telemetry.h"

static void buffer_temizle(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void) {
    float batarya_sicakligi;
    int sarj_yuzdesi;
    char kapi_durumu;
    int fren_pedali;

    printf("--- ELEKTROMOBİL GÜVENLİK KONTROLÜ ---\n");

    printf("Batarya Sıcaklığı (°C): ");
    if (scanf("%f", &batarya_sicakligi) != 1 || batarya_sicakligi < -100.0f || batarya_sicakligi > 200.0f) {
        printf("SONUÇ: HATA: Mantıksız sıcaklık değeri. Lütfen sensör verilerini kontrol edin.\n");
        return 0;
    }

    printf("Şarj Yüzdesi (%%): ");
    if (scanf("%d", &sarj_yuzdesi) != 1 || sarj_yuzdesi < 0 || sarj_yuzdesi > 100) {
        printf("SONUÇ: HATA: İmkansız şarj seviyesi (%%%d). Lütfen sensör verilerini kontrol edin\n", sarj_yuzdesi);
        return 0;
    }

    printf("Kapı Durumu (A/K): ");
    if (scanf(" %c", &kapi_durumu) != 1 || (kapi_durumu != 'A' && kapi_durumu != 'K')) {
        printf("SONUÇ: HATA: Geçersiz karakter. Yalnızca 'A' veya 'K' giriniz.\n");
        return 0;
    }

    printf("Fren Pedalı (1:Basılı, 0:Değil): ");
    if (scanf("%d", &fren_pedali) != 1 || (fren_pedali != 0 && fren_pedali != 1)) {
        printf("SONUÇ: HATA: Geçersiz fren pedalı verisi. Yalnızca 1 veya 0 giriniz.\n");
        return 0;
    }

    if (batarya_sicakligi > 60.0f) {
        printf("SONUÇ: KRİTİK HATA: Motor Aşırı Isındı! Sürüş Engellendi.\n");
        return 0;
    } else if (sarj_yuzdesi < 10) {
        printf("SONUÇ: UYARI: Batarya Kritik Seviyede! Sürüş Başlatılamaz.\n");
        return 0;
    } else if (kapi_durumu == 'A') {
        printf("SONUÇ: HATA: Kapılar Açık! Lütfen Kapatınız.\n");
        return 0;
    } else if (fren_pedali == 0) {
        printf("SONUÇ: BİLGİ: Güvenlik için frene basarak tekrar deneyin.\n");
        return 0;
    }

    printf("SONUÇ: BAŞARILI: SİSTEM HAZIR. MOTOR BAŞLATILIYOR...\n");

    srand((unsigned int)time(NULL));
    sistemi_kur(batarya_sicakligi, sarj_yuzdesi);

    while (sistem_calisiyor_mu()) {
        int secim = 0;

        printf("\nTUFAN ELEKTROMOBİL SÜRÜŞ SİMÜLASYONU\n");
        printf("1. Gaza Bas\n");
        printf("2. Frene Bas\n");
        printf("3. Rejeneratif Frenleme Yap\n");
        printf("4. Anlık Telemetri ve İstatistikleri Oku\n");
        printf("5. Sistemi Kapat\n");
        printf("Seçiminiz: ");

        if (scanf("%d", &secim) != 1) {
            buffer_temizle();
            printf("[UYARI] Gecersiz giris! Lutfen 1-5 arasinda bir sayi girin.\n");
            continue;
        }
        buffer_temizle();

        switch (secim) {
            case 1:
                gaza_bas();
                break;
            case 2:
                frene_bas();
                break;
            case 3:
                rejen_fren();
                break;
            case 4:
                telemetri_ve_istatistik_yazdir();
                break;
            case 5:
                sistemi_kapat();
                break;
            default:
                printf("[UYARI] Lutfen 1 ile 5 arasinda bir secenek girin.\n");
                break;
        }
    }

    return 0;
}