#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_SATIR 10
#define MAX_SUTUN 10
#define MAX_KULLANICI_SAYISI 100
#define MAX_YIYECEK_SIPARIS 10

enum KoltukDurumu {
    BOS,
    DOLU
};

struct Kullanici {
    char ad[50];
    char soyad[30];
    char kullaniciAdi[30];
    char sifre[20];
};

struct Odeme {
    float nakit;
    struct {
        char kartNo[16];
        char sonKullanmaTarihi[5];
        char guvenlikKodu[3];
    } krediKarti;
};

struct Yiyecek {
    char ad[30];
    float fiyat;
};

void kullaniciKaydet(struct Kullanici *kullanicilar, int *kullaniciSayisi, struct Kullanici yeniKullanici) {
    kullanicilar[*kullaniciSayisi] = yeniKullanici;
    (*kullaniciSayisi)++;

    // Kullanýcý bilgilerini dosyaya kaydet
    FILE *dosya = fopen("kullanicilar.txt", "a");
    if (dosya != NULL) {
        fprintf(dosya, "%s %s %s %s\n", yeniKullanici.ad, yeniKullanici.soyad, yeniKullanici.kullaniciAdi, yeniKullanici.sifre);
        fclose(dosya);
    } else {
        printf("\t\t\tDosya acilamadi!\n");
    }
}

int kullaniciGirisKontrol(struct Kullanici *kullanicilar, int kullaniciSayisi, char girilenKullaniciAdi[30], char girilenSifre[20]) {
    int i;
    for (i = 0; i < kullaniciSayisi; i++) {
        if (strcmp(girilenKullaniciAdi, kullanicilar[i].kullaniciAdi) == 0 &&
            strcmp(girilenSifre, kullanicilar[i].sifre) == 0) {
            return i; // Kullanýcý bulundu, dizin numarasýný döndür
        }
    }
    return -1; // Kullanýcý bulunamadý
}

int kullaniciKontrol(struct Kullanici *kullanicilar, int kullaniciSayisi, char girilenKullaniciAdi[30]) {
    int i;
    for (i = 0; i < kullaniciSayisi; i++) {
        if (strcmp(girilenKullaniciAdi, kullanicilar[i].kullaniciAdi) == 0) {
            return i; // Kullanýcý adý mevcut, dizin numarasýný döndür
        }
    }
    return -1; // Kullanýcý adý mevcut deðil
}

void koltuklariGoster(enum KoltukDurumu koltuklar[MAX_SATIR][MAX_SUTUN]) {
    printf("\n\t\t\t|Mevcut koltuk durumu:\n");

    int i, j;
    printf("\t\t\t   ");
    for (i = 0; i < MAX_SUTUN; i++) {
        printf("%c ", 'A' + i);
    }
    printf("\t\t\t\n");

    for (i = 0; i < MAX_SATIR; i++) {
        printf("\t\t\t%2d ", i + 1);
        for (j = 0; j < MAX_SUTUN; j++) {
            if (koltuklar[i][j] == BOS) {
                printf("O "); // Boþ koltuk
            } else {
                printf("X "); // Dolu koltuk
            }
        }
        printf("\n");
    }
}
void rastgeleBiletNumarasiEkle() {
    // Rastgele bilet numarasý oluþtur
    int biletNumarasi = rand() % 10000 + 1000; // 1000 ile 9999 arasýnda rastgele bir sayý

    printf("\t\t\t |Bilet Numaraniz: %d\n", biletNumarasi);
}

void koltukRezervasyonuYap(enum KoltukDurumu koltuklar[MAX_SATIR][MAX_SUTUN], int satir, int sutun, float *toplamUcret, int *biletSayisi, float fiyat) {
    if (satir < 1 || satir > MAX_SATIR || sutun < 0 || sutun >= MAX_SUTUN) {
        printf("\t\t\t |Gecersiz koltuk secimi. Lutfen tekrar deneyin.\n");
        return;
    }

    if (koltuklar[satir - 1][sutun] == BOS) {
        koltuklar[satir - 1][sutun] = DOLU;
        printf("\t\t\t |Rezervasyon basariyla yapildi!\n");
        printf("\t\t\t |Secilen koltuk: %c%d\n", 'A' + sutun, satir);

        Sleep(1500);
        system("cls");


        *toplamUcret += fiyat; // Toplam ücreti güncelle

        // Öðrenci indirimi kontrolü
        char cevap;
        printf("\t\t\t |Ogrenci misiniz? (E/H): ");
        scanf(" %c", &cevap); // Boþluk karakteri önceki scanf'den kalan newline karakterini alýr
        if (cevap == 'E' || cevap == 'e') {
            *toplamUcret -= fiyat * 0.1; // %10 indirim
            printf("\t\t\t |Ogrenci indirimi uygulandi!\n");
            Sleep(1500);
            system("cls");
        }
        Sleep(1500);
        system("cls");

        printf("\t\t\t |Ucret: %.2f TL\n", *toplamUcret);
         rastgeleBiletNumarasiEkle();// Kullanýcýya güncel ücreti göster
    } else {
        printf("\t\t\t |Uzgunuz, koltuk zaten dolu. Lutfen baska bir koltuk secin.\n");
    }
}

void odemeYap(float toplamUcret) {
    if (toplamUcret > 0) {
        struct Odeme odeme;
        int secim;

        printf("\t\t\t ---------------------------------------------\n");
        printf("\t\t\t |Odeme secenekleri                        ***\n");
        printf("\t\t\t ---------------------------------------------\n");
        printf("\t\t\t |1| Nakit                                 ***\n");
        printf("\t\t\t ---------------------------------------------\n");
        printf("\t\t\t |2| Kredi Karti                           ***\n");
        printf("\t\t\t ---------------------------------------------\n");
        printf("\t\t\t |Seciminizi yapin: ");
        scanf("%d", &secim);

        switch (secim) {
            case 1:
                printf("\t\t\t |Toplam ucret: %.2f TL\n", toplamUcret);
                printf("\t\t\t |Nakit odeme secildi.\n");
                printf("\t\t\t |Odemenizi yapabilirsiniz. Tesekkurler!\n");
                Sleep(2000);
                system("cls");
                break;
            case 2:
                printf("\t\t\t |Toplam ucret: %.2f TL\n", toplamUcret);
                printf("\t\t\t |Kredi karti bilgilerinizi girin\n");
                printf("\t\t\t |Kart No: ");
                scanf("%s", odeme.krediKarti.kartNo);
                printf("\t\t\t |Son Kullanma Tarihi (AA/YY): ");
                scanf("%s", odeme.krediKarti.sonKullanmaTarihi);
                printf("\t\t\t |Guvenlik Kodu: ");
                scanf("%s", odeme.krediKarti.guvenlikKodu);
                printf("\t\t\t |Odemeniz alindi. Tesekkurler!\n");
                Sleep(2000);
                system("cls");
                break;
            default:
                printf("\t\t\t |Gecersiz secim!\n");
        }

        // Ödeme yapýldýktan sonra bilet numarasýný yazdýr

    } else {
        //printf("Odeme yapmaniza gerek yok. Sepetinizde urun bulunmamaktadir.\n");

    }
}

void yiyecekSiparisAl(struct Yiyecek *menu, int menuBoyutu) {
    int i, adet;
    float toplamFiyat = 0;
    int secim;
    struct Yiyecek siparisler[MAX_YIYECEK_SIPARIS];

    printf("\n\t\t\t |Yiyecek & Icecek Menusu:\n");
    printf("\t\t\t -----------------------------------------------------\n");
    for (i = 0; i < menuBoyutu; i++) {
        printf("\t\t\t |%d| %s                          %.2f TL|\n", i + 1, menu[i].ad, menu[i].fiyat);
        printf("\t\t\t -----------------------------------------------------\n");
    }
    printf("\t\t\t |Seciminizi yapin (0 basarak siparis vermekten vazgecebilirsiniz): ");
    scanf("%d", &secim);


    i = 0;
    while (secim != 0 && i < MAX_YIYECEK_SIPARIS) {
        if (secim > 0 && secim <= menuBoyutu) {
            printf("\t\t\t |Adet girin: ");
            scanf("%d", &adet);
            siparisler[i] = menu[secim - 1];
            toplamFiyat += menu[secim - 1].fiyat * adet; // Adet deðeri kullanýlýyor
            i++;
        } else {
            printf("\t\t\t |Gecersiz secim!\n");
        }
        printf("\t\t\t |Siparisiniza eklemek istediginiz baska bir urun secin \n \t\t\t (0'a basarak odeme islemine gecebilirsiniz.): ");
        scanf("%d", &secim);
        system("cls");
    }
int j;
    if (i > 0) {
        printf("\n\t\t\t |Siparisleriniz:\n");
        for ( j = 0; j < i; j++) {
            printf("\t\t\t  *%s x%d - %.2f TL\n", siparisler[j].ad, adet, siparisler[j].fiyat * adet);
        }
        printf("\t\t\t |Toplam: %.2f TL\n", toplamFiyat);
        // Ödeme yapýlmasý gerektiðini belirten bir mesaj yazdýr
        printf("\t\t\t |Odeme sayfasina yonlendiriliyorsunuz...\n");
        Sleep(4000);
        system("cls");
        odemeYap(toplamFiyat); // Ödeme yapma fonksiyonunu çaðýr
        system("cls");
    } else {
        printf("\t\t\t |Sepetinizde urun bulunmamaktadir.\n");
    }
}

void kayitOl(struct Kullanici *kullanicilar, int *kullaniciSayisi) {
    struct Kullanici yeniKullanici;
    printf("\n\t\t\t |Adinizi giriniz: ");
    scanf("%s", yeniKullanici.ad);
    printf("\t\t\t |Soyadinizi giriniz: ");
    scanf("%s", yeniKullanici.soyad);

    // Kullanýcý adýný kontrol etmek için bir döngü oluþtur
    int kullaniciIndex;
    do {
        printf("\t\t\t |Kullanici adinizi giriniz: ");
        scanf("%s", yeniKullanici.kullaniciAdi);
        kullaniciIndex = kullaniciKontrol(kullanicilar, *kullaniciSayisi, yeniKullanici.kullaniciAdi);
        if (kullaniciIndex != -1) {
            printf("\t\t\t |Bu kullanici adi zaten alinmis. Lutfen baska bir kullanici adi secin.\n");
        }
    } while (kullaniciIndex != -1);

    printf("\t\t\t |Sifrenizi giriniz: ");
    scanf("%s", yeniKullanici.sifre);
    kullaniciKaydet(kullanicilar, kullaniciSayisi, yeniKullanici);
    system("cls");
}

int koltukSecimSor() {
    int secim;
    printf("\t\t\t ---------------------------------------------\n");
    printf("\t\t\t |1| Koltuk durumunu goster               ***|\n");
    printf("\t\t\t ---------------------------------------------\n");
    printf("\t\t\t |2| Koltuk rezervasyonu yap              ***|\n");
    printf("\t\t\t ---------------------------------------------\n");
    printf("\t\t\t |3| Odeme tutari                         ***|\n");
    printf("\t\t\t ---------------------------------------------\n");
    printf("\t\t\t |4| Yiyecek & Icecek Siparisi            ***|\n");
    printf("\t\t\t ---------------------------------------------\n");
    printf("\t\t\t |5| Cikis                                ***|\n");
    printf("\t\t\t ---------------------------------------------\n");
    printf("\t\t\t |Bir secenek girin: ");
    scanf("%d", &secim);
    system("cls");
    return secim;

}

/*void print_with_animation(const char *text) {
    while (*text) {
        printf("%c", *text++);
        fflush(stdout);  // Çýktýyý hemen ekrana yazdýrmak için
        usleep(5000);   // 5 milisaniye bekle
    }
}
*/


void klaketAc()
{
	printf("\t\t\t                   ___________                       \n");
    printf("\t\t\t                  /          /                       \n");
    printf("\t\t\t                 /          /                        \n");
    printf("\t\t\t                /          /                         \n");
    printf("\t\t\t               /          /                          \n");
    printf("\t\t\t              /          /                           \n");
    printf("\t\t\t             /          /                            \n");
    printf("\t\t\t            /          /                             \n");
    printf("\t\t\t           /          /                              \n");
    printf("\t\t\t          /          /                               \n");
    printf("\t\t\t         /          /                                \n");
    printf("\t\t\t        /          /                                 \n");
    printf("\t\t\t       /          /                                  \n");
    printf("\t\t\t      /          /                                   \n");
    printf("\t\t\t   __/__________/____________________________________\n");
    printf("\t\t\t   |                                                |\n");
    printf("\t\t\t   |________________________________________________|\n");
    printf("\t\t\t   |                                                |\n");
    printf("\t\t\t   |              CineJABA Sinemalari               |\n");
    printf("\t\t\t   |________________________________________________|\n");
    printf("\t\t\t   |                                                |\n");
    printf("\t\t\t   |   __________________________________________   |\n");
    printf("\t\t\t   |  |                    |                     |  |\n");
    printf("\t\t\t   |  |     Ders Adi:      |   Programlama T.    |  |\n");
    printf("\t\t\t   |  |____________________|_____________________|  |\n");
    printf("\t\t\t   |  |                    |                     |  |\n");
    printf("\t\t\t   |  |       Donem:       |          2          |  |\n");
    printf("\t\t\t   |  |____________________|_____________________|  |\n");
    printf("\t\t\t   |________________________________________________|\n");
}

void klaketKapa()
    {
    printf("\t\t\t                                                     \n");
    printf("\t\t\t                                                     \n");
    printf("\t\t\t                                                     \n");
    printf("\t\t\t                                                     \n");
    printf("\t\t\t                                                     \n");
    printf("\t\t\t                                                     \n");
    printf("\t\t\t                                                     \n");
    printf("\t\t\t                                                     \n");
    printf("\t\t\t                                                     \n");
    printf("\t\t\t                                                     \n");
    printf("\t\t\t                                                     \n");
    printf("\t\t\t                                                     \n");
    printf("\t\t\t      ____________________________________________   \n");
    printf("\t\t\t     /                                            \\  \n");
    printf("\t\t\t    /                                              \\ \n");
    printf("\t\t\t   /________________________________________________\\\n");
    printf("\t\t\t   |                                                |\n");
    printf("\t\t\t   |                                                |\n");
    printf("\t\t\t   |________________________________________________|\n");
    printf("\t\t\t   |                                                |\n");
    printf("\t\t\t   |              CineJABA Sinemalari               |\n");
    printf("\t\t\t   |________________________________________________|\n");
    printf("\t\t\t   |                                                |\n");
    printf("\t\t\t   |   __________________________________________   |\n");
    printf("\t\t\t   |  |                    |                     |  |\n");
    printf("\t\t\t   |  |     Ders Adi:      |   Programlama T.    |  |\n");
    printf("\t\t\t   |  |____________________|_____________________|  |\n");
    printf("\t\t\t   |  |                    |                     |  |\n");
    printf("\t\t\t   |  |       Donem:       |          2          |  |\n");
    printf("\t\t\t   |  |____________________|_____________________|  |\n");
    printf("\t\t\t   |________________________________________________|\n");
	}



int main() {
    /*print_with_animation("___________________________________________________\n");
    print_with_animation("|.||.||.||.||.||.||.||.||.||.||.||.||.||.||.||.||.|\n");
    print_with_animation("|.||.||.||.||.|                     |.||.||.||.||.|\n");
    print_with_animation("|.||.||.||.|                           |.||.||.||.|\n");
    print_with_animation("|.||.||.|                                 |.||.||.|\n");
    print_with_animation("|.||.|                                       |.||.|\n");
    print_with_animation("|.|             CineJABA Sinemalari             |.|\n");
    print_with_animation("|.|               HOS GELDINIZ!                 |.|\n");
    print_with_animation("|.|                                             |.|\n");
    print_with_animation("|.|                                             |.|\n");
    print_with_animation("|.|                                             |.|\n");
    print_with_animation("|.|                                             |.|\n");
    print_with_animation("---------------------------------------------------\n\n");
    */
    klaketAc();
    Sleep(500);
    system("cls");
    klaketKapa();
    Sleep(500);
    system("cls");
    klaketAc();
    Sleep(500);
    system("cls");
    klaketKapa();
    Sleep(500);
    system("cls");
    klaketAc();
    Sleep(500);
    system("cls");
    klaketKapa();
    Sleep(500);
    system("cls");
    klaketAc();
    Sleep(500);
    system("cls");
    klaketKapa();
    Sleep(500);
    system("cls");
    klaketAc();
    Sleep(500);
    system("cls");
    klaketKapa();
    Sleep(1500);
    system("cls");




    /*system("cls");*/

    struct Kullanici kullar[MAX_KULLANICI_SAYISI];
    int kullaniciSayisi = 0;

    FILE *dosya = fopen("kullanicilar.txt", "r");
    if (dosya != NULL) {
        while (fscanf(dosya, "%s %s %s %s", kullar[kullaniciSayisi].ad, kullar[kullaniciSayisi].soyad, kullar[kullaniciSayisi].kullaniciAdi, kullar[kullaniciSayisi].sifre) != EOF) {
            kullaniciSayisi++;
        }
        fclose(dosya);
    } else {
        printf("\t\t\tDosya acilamadi!\n");
    }
    system("cls");

    struct Yiyecek menu[] = {
        {"Misir         ", 10.0},
        {"Patlamis Misir", 15.0},
        {"Kola           ", 8.0},
        {"Su             ", 5.0},
        {"Hotdog        ", 12.0}
    };

    int islem;
    int islemuc;
    int filmsec;
    int koltukSatir;
    char koltukSutun;

    do {
        printf("\t\t\t ----------------------------------------\n");
        printf("\t\t\t |1| Yeni Kayit                      ***|\n");
        printf("\t\t\t ----------------------------------------\n");
        printf("\t\t\t |2| Giris Yap                       ***|\n");
        printf("\t\t\t ----------------------------------------\n");
		printf("\t\t\t |3| Programi kapat                  ***|\n");
		printf("\t\t\t ----------------------------------------\n");
        printf("\n\t\t\t |Seciminizi girin : ");
        scanf("%d", &islem);
        system("cls");


        if (islem == 1) {
            kayitOl(kullar, &kullaniciSayisi);
        } else if (islem == 2) {
            char girilenKullaniciAdi[30];
            char girilenSifre[20];
            printf("\n\t\t\t |Kullanici adinizi giriniz: ");
            scanf("%s", girilenKullaniciAdi);
            printf("\t\t\t |Sifrenizi giriniz: ");
            scanf("%s", girilenSifre);
            system("cls");
            int kullaniciIndex = kullaniciGirisKontrol(kullar, kullaniciSayisi, girilenKullaniciAdi, girilenSifre);
            if (kullaniciIndex != -1) {
                    system("cls");
                printf("\n\t\t\t |Giris basarili, hos geldiniz %s!\n", kullar[kullaniciIndex].ad);
                printf("\t\t\t ----------------------------------------\n");
                printf("\t\t\t |1| Film secimi                     ***|\n");
                printf("\t\t\t ----------------------------------------\n");
                printf("\t\t\t |2| Cikis yap                       ***|\n");
                printf("\t\t\t ----------------------------------------\n");
                printf("\n\t\t\t |Yapmak istediginiz islemi seciniz: ");
                scanf("%d", &islemuc);
            system("cls");

                if (islemuc == 1) {
                    printf("\t\t\t:***************************VIZYONDAKI FILMLER***************************:\n");
                    printf("\t\t\t: Salon 1  Ataturk         (Biyografi)             17.30 / 19.30 / 21.30 :\n");
                    printf("\t\t\t -------------------------------------------------------------------------\n");
                    printf("\t\t\t: Salon 2  The Killer      (Gerilim)               17.30 / 19.30 / 21.30 :\n");
                    printf("\t\t\t -------------------------------------------------------------------------\n");
                    printf("\t\t\t: Salon 3  The Godfather   (Suc/Polisiye)          17.30 / 19.30 / 21.30 :\n");
                    printf("\t\t\t -------------------------------------------------------------------------\n");
                    printf("\t\t\t: Salon 4  Kolpacino       (Komedi)                17.30 / 19.30 / 21.30 :\n");
                    printf("\t\t\t -------------------------------------------------------------------------\n");
                    printf("\t\t\t: Salon 5  The Gray Man    (Aksiyon/Gerilim)       17.30 / 19.30 / 21.30 :\n");
                    printf("\t\t\t -------------------------------------------------------------------------\n");
                    printf("\t\t\t: Salon 6  Passengers      (Bilim kurgu/Romantik)  17.30 / 19.30 / 21.30 :\n");
                    printf("\t\t\t -------------------------------------------------------------------------\n");
                    printf("\t\t\t: Salon 7  Suikast Treni   (Aksiyon/Gerilim)       17.30 / 19.30 / 21.30 :\n");
                    printf("\t\t\t -------------------------------------------------------------------------\n");
                    printf("\t\t\t: Salon 8  Dark Harvest    (Korku)                 17.30 / 19.30 / 21.30 :\n");
                    printf("\t\t\t -------------------------------------------------------------------------\n");
                    printf("\t\t\t: Salon 9  Testere         (Korku)                 17.30 / 19.30 / 21.30 :\n");
                    printf("\t\t\t -------------------------------------------------------------------------\n");
                    printf("\t\t\t: Salon 10 Sansli Biri     (Romantik)              17.30 / 19.30 / 21.30 :\n");
                    printf("\t\t\t -------------------------------------------------------------------------\n");
                    printf("\t\t\t: Salon 11 Dag 2           (Savas/Aksiyon)         17.30 / 19.30 / 21.30 :\n");
                    printf("\t\t\t:************************************************************************:\n");
                    printf("\n\t\t\t |Izlemek istediginiz filmi secin: ");
                    scanf("%d",&filmsec);
                      system("cls");

                       if (filmsec < 1 || filmsec> 11) {
            printf("\t\t\t**Gecersiz film secimi. Lutfen tekrar deneyin.\n");
            continue;
        }


                    switch (filmsec) {
            case 1:
            printf("\n\t\t\t |Sectiginiz film: Ataturk (Biyografi)\n");break;
            case 2:
            printf("\n\t\t\t |Sectiginiz film: The Killer (Gerlilim)\n");break;
            case 3:
            printf("\n\t\t\t |Sectiginiz film: The Godfather (Suc/Polisiye)\n");break;
            case 4:
            printf("\n\t\t\t |Sectiginiz film: Kolpacino (Komedi)\n");break;
            case 5:
            printf("\n\t\t\t |Sectiginiz film: The Gray Man (Aksiyon/Gerlilim)\n");break;
            case 6:
            printf("\n\t\t\t |Sectiginiz film: Passengers (Bilim kurgu/Romantik)\n");break;
            case 7:
            printf("\n\t\t\t |Sectiginiz film: Suikast Treni (Aksiyon/Gerilim)\n");break;
            case 8:
            printf("\n\t\t\t |Sectiginiz film: Dark Harvest (Korku)\n");break;
            case 9:
            printf("\n\t\t\t |Sectiginiz film: Testere (Korku)\n");break;
            case 10:
            printf("\n\t\t\t |Sectiginiz film: Sansli Biri (Romantik)\n");break;
            case 11:
            printf("\n\t\t\t |Sectiginiz film: Dag 2 (Savas/Aksiyon)\n");break;

            default:printf("\n\t\t\t**Hatali tuslama yaptiniz\n");
        }

        time_t tarih;
    struct tm *mevcut_zaman, *max_rezervasyon_zamani;

    // Sistem tarihini almak
    time(&tarih);
    mevcut_zaman = localtime(&tarih);
    // Mevcut tarihi ekrana yazdýrmak
    printf("\t\t\t |Bugunun tarihi: %d-%d-%d\n", mevcut_zaman->tm_mday, mevcut_zaman->tm_mon + 1, mevcut_zaman->tm_year + 1900);
    printf("\t\t\t -----------------------------------------\n");

    // Kullanýcýdan rezervasyon tarihi almak için deðiþkenler
    int gun, ay, yil;
    int gunSecimi, saat;

    // Saat seçimini almak için kullanýcýdan giriþ iste
    printf("\t\t\t |Rezervasyon yapmak istediginiz tarihi giriniz \n\t\t\t (gun-ay-yil olarak / 3 gune kadar rezervasyon alabilirsiniz): ");
     while (1) {
            scanf("%d-%d-%d", &gun, &ay, &yil);

    // Kullanýcýdan alýnan tarih bilgilerini struct tm'ye yerleþtir
    struct tm rezervasyon_zamani = *mevcut_zaman;
    rezervasyon_zamani.tm_mday = gun;
    rezervasyon_zamani.tm_mon = ay - 1;
    rezervasyon_zamani.tm_year = yil - 1900;

    // Zamaný normalleþtir
    mktime(&rezervasyon_zamani);

    // Maksimum rezervasyon zamanýný hesapla (3 gün sonrasý)
    max_rezervasyon_zamani = localtime(&tarih);
    max_rezervasyon_zamani->tm_mday += 3;
    mktime(max_rezervasyon_zamani);
 // Girilen rezervasyon tarihini ve maksimum rezervasyon tarihini karþýlaþtýrma
    if (difftime(mktime(&rezervasyon_zamani), tarih) >= 0 && difftime(mktime(&rezervasyon_zamani), mktime(max_rezervasyon_zamani)) <= 0) { system("cls");
        printf("\t\t\t |Rezervasyon tarihi gecerli: %02d-%02d-%04d\n", rezervasyon_zamani.tm_mday, rezervasyon_zamani.tm_mon + 1, rezervasyon_zamani.tm_year + 1900);
         break; // Geçerli bir tarih girildiği için döngüden çık

        system("cls");

    } else {
        system("cls");
        printf("\t\t\t |Gecersiz tarih! Rezervasyon sadece bugunden itibaren 3 gun icinde yapilabilir.\n");
        printf("\t\t\t |Secmek istediginiz tarihi 26-05-2024 seklinde giriniz.\n");
        printf("\t\t\t |Lutfen gecerli bir tarih giriniz: ");
    }

}
            int validSelection = 0; // Geçerli seçim yapýlana kadar döngü devam edecek
                    if(filmsec==1){

                        while (!validSelection) {
                            // Saat seçimini kullanýcýdan al
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |1.| Seans        Salon 1          17.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |2.| Seans        Salon 1          19.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |3.| Seans        Salon 1          21.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\n\t\t\t |Lutfen seans numarasi seciniz: ");
                            scanf("%d", &saat);
                            system("cls");

                            switch(saat) {
                                case 1:
                                    printf("\n\t\t\t=>Sectiginiz Salon 1\n\t\t\t|Saat 17.30'da basliyor\n");
                                    validSelection = 1; // Geçerli seçim yapýldý
                                    break;
                                case 2:
                                    printf("\n\t\t\t=>Sectiginiz Salon 1\n\t\t\t|Saat 19.30'da basliyor\n");
                                    validSelection = 1; // Geçerli seçim yapýldý
                                    break;
                                case 3:
                                    printf("\n\t\t\t=>Sectiginiz Salon 1\n\t\t\t|Saat 21.30'da basliyor\n");
                                    validSelection = 1; // Geçerli seçim yapýldý
                                    break;
                                default:
                                    printf("\t\t\t**Hatali tuslama yaptiniz, lutfen tekrar deneyiniz.\n");
                            }
                        }
                    }

                    if(filmsec==2){
                        while (!validSelection) {
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |1.| Seans       Salon 2           17.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |2.| Seans       Salon 2           19.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |3.| Seans       Salon 2           21.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\n\t\t\t |Lutfen seans numarasi seciniz: ");
                            scanf("%d",&saat);
                            system("cls");


                            switch(saat){
                                case 1:
                                    printf("\n\t\t\t=>Sectiginiz Salon 2\n\t\t\t|Saat 17.30'da basliyor\n");
                                    validSelection = 2;
                                    break;
                                case 2:
                                    printf("\n\t\t\t=>Sectiginiz Salon 2\n\t\t\t|Saat 19.30'da basliyor\n");
                                    validSelection = 2;
                                    break;
                                case 3:
                                    printf("\n\t\t\t=>Sectiginiz Salon 2\n\t\t\t|Saat 21.30'da basliyor\n");
                                    validSelection = 2;
                                    break;

                                default:
                                    printf("\t\t\t**Hatali tuslama yaptiniz, lutfen tekrar deneyiniz.\n");

            }
        }
    }

                    if(filmsec==3){
                        while (!validSelection) {
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |1.| Seans       Salon 3           17.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |2.| Seans       Salon 3           19.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |3.| Seans       Salon 3           21.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\n\t\t\t |Lutfen seans numarasi seciniz: ");
                            scanf("%d",&saat);
                            system("cls");


                            switch(saat){
                                case 1:
                                    printf("\n\t\t\t=>Sectiginiz Salon 3\n\t\t\t|Saat 17.30'da basliyor\n");
                                    validSelection = 3;
                                    break;
                                case 2:
                                    printf("\n\t\t\t=>Sectiginiz Salon 3\n\t\t\t|Saat 19.30'da basliyor\n");
                                    validSelection = 3;
                                    break;
                                case 3:
                                    printf("\n\t\t\t=>Sectiginiz Salon 3\n\t\t\t|Saat 21.30'da basliyor\n");
                                    validSelection = 3;
                                    break;

                                default:
                                    printf("\t\t\t**Hatali tuslama yaptiniz, lutfen tekrar deneyiniz.\n");

                            }
                        }
                    }

                    if(filmsec==4){
                        while (!validSelection) {
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |1.| Seans       Salon 4           17.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |2.| Seans       Salon 4           19.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |3.| Seans       Salon 4           21.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\n\t\t\t |Lutfen seans numarasi seciniz: ");
                            scanf("%d",&saat);
                            system("cls");


                            switch(saat){
                                case 1:
                                    printf("\n\t\t\t=>Sectiginiz Salon 4\n\t\t\t|Saat 17.30'da basliyor\n");
                                    validSelection = 4;
                                    break;
                                case 2:
                                    printf("\n\t\t\t=>Sectiginiz Salon 4\n\t\t\t|Saat 19.30'da basliyor\n");
                                    validSelection = 4;
                                    break;
                                case 3:
                                    printf("\n\t\t\t=>Sectiginiz Salon 4\n\t\t\t|Saat 21.30'da basliyor\n");
                                    validSelection = 4;
                                    break;

                                default:
                                    printf("\t\t\t**Hatali tuslama yaptiniz, lutfen tekrar deneyiniz.\n");

                            }
                        }
                    }

                    if(filmsec==5){
                        while (!validSelection) {
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |1.| Seans       Salon 5           17.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |2.| Seans       Salon 5           19.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |3.| Seans       Salon 5           21.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\n\t\t\t |Lutfen seans numarasi seciniz: ");
                            scanf("%d",&saat);
                            system("cls");


                            switch(saat){
                                case 1:
                                    printf("\n\t\t\t=>Sectiginiz Salon 5\n\t\t\t|Saat 17.30'da basliyor\n");
                                    validSelection = 5;
                                    break;
                                case 2:
                                    printf("\n\t\t\t=>Sectiginiz Salon 5\n\t\t\t|Saat 19.30'da basliyor\n");
                                    validSelection = 5;
                                    break;
                                case 3:
                                    printf("\n\t\t\t=>Sectiginiz Salon 5\n\t\t\t|Saat 21.30'da basliyor\n");
                                    validSelection = 5;
                                    break;

                                default:
                                    printf("\t\t\t**Hatali tuslama yaptiniz, lutfen tekrar deneyiniz.\n");

                            }
                        }
                    }

                    if(filmsec==6){
                        while (!validSelection) {
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |1.| Seans       Salon 6           17.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |2.| Seans       Salon 6           19.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |3.| Seans       Salon 6           21.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\n\t\t\t |Lutfen seans numarasi seciniz: ");
                            scanf("%d",&saat);
                            system("cls");



                            switch(saat){
                                case 1:
                                    printf("\n\t\t\t=>Sectiginiz Salon 6\n\t\t\t|Saat 17.30'da basliyor\n");
                                    validSelection = 6;
                                    break;
                                case 2:
                                    printf("\n\t\t\t=>Sectiginiz Salon 6\n\t\t\t|Saat 19.30'da basliyor\n");
                                    validSelection = 6;
                                    break;
                                case 3:
                                    printf("\n\t\t\t=>Sectiginiz Salon 6\n\t\t\t|Saat 21.30'da basliyor\n");
                                    validSelection = 6;
                                    break;

                                default:
                                    printf("\t\t\t**Hatali tuslama yaptiniz, lutfen tekrar deneyiniz.\n");

                            }
                        }
                    }

                    if(filmsec==7){
                        while (!validSelection) {
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |1.| Seans       Salon 7           17.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |2.| Seans       Salon 7           19.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |3.| Seans       Salon 7           21.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\n\t\t\t |Lutfen seans numarasi seciniz: ");
                            scanf("%d",&saat);
                            system("cls");



                            switch(saat){
                                case 1:
                                    printf("\n\t\t\t=>Sectiginiz Salon 7\n\t\t\t|Saat 17.30'da basliyor\n");
                                    validSelection = 7;
                                    break;
                                case 2:
                                    printf("\n\t\t\t=>Sectiginiz Salon 7\n\t\t\t|Saat 19.30'da basliyor\n");
                                    validSelection = 7;
                                    break;
                                case 3:
                                    printf("\n\t\t\t=>Sectiginiz Salon 7\n\t\t\t|Saat 21.30'da basliyor\n");
                                    validSelection = 7;
                                    break;

                                default:
                                    printf("\t\t\t**Hatali tuslama yaptiniz, lutfen tekrar deneyiniz.\n");

                            }
                        }
                    }

                    if(filmsec==8){
                        while (!validSelection) {
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |1.| Seans       Salon 8           17.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |2.| Seans       Salon 8           19.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |3.| Seans       Salon 8           21.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\n\t\t\t |Lutfen seans numarasi seciniz: ");
                            scanf("%d",&saat);
                            system("cls");



                            switch(saat){
                                case 1:
                                    printf("\n\t\t\t=>Sectiginiz Salon 8\n\t\t\t|Saat 17.30'da basliyor\n");
                                    validSelection = 8;
                                    break;
                                case 2:
                                    printf("\n\t\t\t=>Sectiginiz Salon 8\n\t\t\t|Saat 19.30'da basliyor\n");
                                    validSelection = 8;
                                    break;
                                case 3:
                                    printf("\n\t\t\t=>Sectiginiz Salon 8\n\t\t\t|Saat 21.30'da basliyor\n");
                                    validSelection = 8;
                                    break;

                                default:
                                    printf("\t\t\t**Hatali tuslama yaptiniz, lutfen tekrar deneyiniz.\n");

                            }
                        }
                    }

                    if(filmsec==9){
                        while (!validSelection) {
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |1.| Seans       Salon 9           17.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |2.| Seans       Salon 9           19.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |3.| Seans       Salon 9           21.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\n\t\t\t |Lutfen seans numarasi seciniz: ");
                            scanf("%d",&saat);
                            system("cls");



                            switch(saat){
                                case 1:
                                    printf("\n\t\t\t=>Sectiginiz Salon 9\n\t\t\t|Saat 17.30'da basliyor\n");
                                    validSelection = 9;
                                    break;
                                case 2:
                                    printf("\n\t\t\t=>Sectiginiz Salon 9\n\t\t\t|Saat 19.30'da basliyor\n");
                                    validSelection = 9;
                                    break;
                                case 3:
                                    printf("\n\t\t\t=>Sectiginiz Salon 9\n\t\t\t|Saat 21.30'da basliyor\n");
                                    validSelection = 9;
                                    break;

                                default:
                                    printf("\t\t\t**Hatali tuslama yaptiniz, lutfen tekrar deneyiniz.\n");


                            }
                        }
                    }

                    if(filmsec==10){
                        while (!validSelection) {
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |1.| Seans       Salon 10          17.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |2.| Seans       Salon 10          19.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |3.| Seans       Salon 10          21.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\n\t\t\t |Lutfen seans numarasi seciniz: ");
                            scanf("%d",&saat);
                            system("cls");



                            switch(saat){
                                case 1:
                                    printf("\n\t\t\t=>Sectiginiz Salon 10\n\t\t\t|Saat 17.30'da basliyor\n");
                                    validSelection = 10;
                                    break;
                                case 2:
                                    printf("\n\t\t\t=>Sectiginiz Salon 10\n\t\t\t|Saat 19.30'da basliyor\n");
                                    validSelection = 10;
                                    break;
                                case 3:
                                    printf("\n\t\t\t=>Sectiginiz Salon 10\n\t\t\t|Saat 21.30'da basliyor\n");
                                    validSelection = 10;
                                    break;

                                default:
                                    printf("\t\t\t**Hatali tuslama yaptiniz, lutfen tekrar deneyiniz.\n");


                            }
                        }
                    }

                    if(filmsec==11){
                        while (!validSelection) {
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |1.| Seans       Salon 11          17.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |2.| Seans       Salon 11          19.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\t\t\t |3.| Seans       Salon 11          21.30\n");
                            printf("\t\t\t ----------------------------------------\n");
                            printf("\n\t\t\t |Lutfen seans numarasi seciniz: ");
                            scanf("%d",&saat);
                            system("cls");



                            switch(saat){
                                case 1:
                                    printf("\n\t\t\t=>Sectiginiz Salon 11\n\t\t\t|Saat 17.30'da basliyor\n");
                                    validSelection = 11;
                                    break;
                                case 2:
                                    printf("\n\t\t\t=>Sectiginiz Salon 11\n\t\t\t|Saat 19.30'da basliyor\n");
                                    validSelection = 11;
                                    break;
                                case 3:
                                    printf("\n\t\t\t=>Sectiginiz Salon 11\n\t\t\t|Saat 21.30'da basliyor\n");
                                    validSelection = 11;
                                    break;

                                default:
                                    printf("\t\t\t**Hatali tuslama yaptiniz, lutfen tekrar deneyiniz.\n");


                            }
                        }
                    }



                    enum KoltukDurumu koltuklar[MAX_SATIR][MAX_SUTUN] = {BOS}; // Tüm koltuklarý boþ olarak baþlat

                    koltuklariGoster(koltuklar);

                    int biletSayisi = 0;
                    float toplamUcret = 0;
                    int secim;
                    do {
                        secim = koltukSecimSor();
                        switch (secim) {
                            case 1:
                                koltuklariGoster(koltuklar);
                                break;
                            case 2:
                                printf("\t\t\t |Koltuk secimi yapiniz (orn: 3B): ");
                                scanf("%d %c", &koltukSatir, &koltukSutun);
                                koltukRezervasyonuYap(koltuklar, koltukSatir, koltukSutun - 'A', &toplamUcret, &biletSayisi, 25.0); // Örnek fiyat, buraya gerçek fiyat gelecek
                                break;
                            case 3:
                                printf("\t\t\t |Film: "); // Seçilen filmi ekrana yazdýr
                                switch(filmsec) {
                                    case 1:
                                        printf("Ataturk\n");
                                        break;
                                    case 2:
                                        printf("The Killer\n");
                                        break;
                                    case 3:
                                        printf("The Godfather\n");
                                        break;
                                    case 4:
                                        printf("Kolpacino\n");
                                        break;
                                    case 5:
                                        printf("The Gray Man\n");
                                        break;
                                    case 6:
                                        printf("Passengers\n");
                                        break;
                                    case 7:
                                        printf("Suikast Treni\n");
                                        break;
                                    case 8:
                                        printf("Dark Harvest\n");
                                        break;
                                    case 9:
                                        printf("Testere\n");
                                        break;
                                    case 10:
                                        printf("Sansli Biri\n");
                                        break;
                                    case 11:printf("Dag 2\n");
                                        break;
                                    default:
                                        printf("\t\t\t***Bilinmeyen film\n");
                                }
                                printf("\t\t\t |Secilen koltuklar: ");
                                int i,j;// Dolu koltuklarý ekrana yazdýr
                                for (i = 0; i < MAX_SATIR; i++) {
                                    for (j = 0; j < MAX_SUTUN; j++) {
                                        if (koltuklar[i][j] == DOLU) {
                                            printf("%c%d ", 'A' + j, i + 1);
                                        }
                                    }
                                }
                                printf("\n");
                                printf("\t\t\t |Odeme tutari: %.2f TL\n", toplamUcret);
                                odemeYap(toplamUcret);

                                // Ödeme yapýldýktan sonra bilet bilgilerini ve ücreti sýfýrla
                                biletSayisi = 0;
                                toplamUcret = 0;
                                break;
                            case 4:
                                yiyecekSiparisAl(menu, sizeof(menu) / sizeof(menu[0]));
                                  odemeYap(toplamUcret);
                                break;
                            case 5:
                                printf("\t\t\t |Bizi tercih ettiginiz icin tesekkurler. Iyi seyirler dileriz!\n");
                                exit(0); // Programý sonlandýr
                            default:
                                printf("\t\t\t**Gecersiz secim!\n");
                        }
                    } while (secim != 5);
                } else if (islemuc == 2) {
                    printf("\t\t\t |Bizi tercih ettiginiz icin tesekkurler. Iyi seyirler dileriz!\n");
                } else {
                    printf("\t\t\t**Gecersiz secim!\n");
                }
            } else {
                printf("\n\t\t\t |Kullanici adi veya sifre hatali!\n");
            }
        } else if (islem == 3) {
            printf("\t\t\t |Bizi tercih ettiginiz icin tesekkurler. Iyi seyirler dileriz!\n");
        } else {
            printf("\t\t\t**Gecersiz secim!\n");
        }
    } while (islem != 3);

    return 0;
}


