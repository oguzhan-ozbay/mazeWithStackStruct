#include "Labirent.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <windows.h>
    #define TEMIZLE "cls"
#else
    #include <unistd.h>
    #define TEMIZLE "clear"
#endif

void labirentInit(Labirent* lab) {
    lab->gercekYukseklik = 0;
    lab->gercekGenislik = 0;
    lab->baslangic.x = -1;
    lab->baslangic.y = -1;
    lab->baslangic.yon = 0;
    lab->cikis.x = -1;
    lab->cikis.y = -1;
    lab->cikis.yon = 0;
    
    for (int i = 0; i < YUKSEKLIK; i++) {
        for (int j = 0; j < GENISLIK; j++) {
            lab->harita[i][j] = ' ';
            lab->orijinalHarita[i][j] = ' ';
            lab->ziyaretEdildi[i][j] = 0;
        }
    }
    
    stackInit(&lab->yol);
}

int haritaYukle(Labirent* lab, const char* dosya) {
    FILE* fp = fopen(dosya, "r");
    
    if (fp == NULL) {
        printf("HATA: %s dosyasi acilamadi!\n", dosya);
        return 0;
    }
    
    printf("Harita dosyasi yukleniyor: %s\n", dosya);
    
    char satir[GENISLIK + 5];
    int satirNo = 0;
    int maxGenislik = 0;
    
    while (fgets(satir, sizeof(satir), fp) != NULL && satirNo < YUKSEKLIK) {
        int uzunluk = strlen(satir);
        
        // Satır sonu karakterlerini kaldır
        while (uzunluk > 0 && (satir[uzunluk-1] == '\n' || satir[uzunluk-1] == '\r')) {
            uzunluk--;
        }
        
        // Boş satırları atla
        if (uzunluk == 0) {
            continue;
        }
        
        // Satırı kopyala
        for (int i = 0; i < uzunluk; i++) {
            lab->harita[satirNo][i] = satir[i];
            lab->orijinalHarita[satirNo][i] = satir[i];
        }
        
        // Satırın geri kalanını boşluk ile doldur
        for (int i = uzunluk; i < GENISLIK; i++) {
            lab->harita[satirNo][i] = ' ';
            lab->orijinalHarita[satirNo][i] = ' ';
        }
        
        if (uzunluk > maxGenislik) {
            maxGenislik = uzunluk;
        }
        
        satirNo++;
    }
    
    lab->gercekYukseklik = satirNo;
    lab->gercekGenislik = maxGenislik;
    
    fclose(fp);
    
    if (lab->gercekYukseklik == 0) {
        printf("HATA: Harita bos!\n");
        return 0;
    }
    
    printf("Harita yuklendi: %d satir x %d sutun\n", 
           lab->gercekYukseklik, lab->gercekGenislik);
    
    return 1;
}

int girisVeCikisiBul(Labirent* lab) {
    printf("\nGiris ve cikis noktalari araniyor...\n");
    
    int girisCount = 0, cikisCount = 0;
    
    // ÖNCELİKLE: Sol ve sağ kenarları tara
    // Sol kenar (sütun 0)
    for (int i = 0; i < lab->gercekYukseklik; i++) {
        if (lab->harita[i][0] == ' ') {
            if (girisCount == 0) {
                lab->baslangic.x = i;
                lab->baslangic.y = 0;
                lab->baslangic.yon = 0;
                girisCount++;
                printf("Giris bulundu: Satir %d, Sutun 0 (Sol kenar)\n", i);
            } else if (cikisCount == 0) {
                lab->cikis.x = i;
                lab->cikis.y = 0;
                lab->cikis.yon = 0;
                cikisCount++;
                printf("Cikis bulundu: Satir %d, Sutun 0 (Sol kenar)\n", i);
            }
        }
    }
    
    // Sağ kenar (son sütun)
    for (int i = 0; i < lab->gercekYukseklik; i++) {
        if (lab->harita[i][lab->gercekGenislik-1] == ' ') {
            if (girisCount == 0) {
                lab->baslangic.x = i;
                lab->baslangic.y = lab->gercekGenislik - 1;
                lab->baslangic.yon = 0;
                girisCount++;
                printf("Giris bulundu: Satir %d, Sutun %d (Sag kenar)\n", i, lab->gercekGenislik-1);
            } else if (cikisCount == 0) {
                lab->cikis.x = i;
                lab->cikis.y = lab->gercekGenislik - 1;
                lab->cikis.yon = 0;
                cikisCount++;
                printf("Cikis bulundu: Satir %d, Sutun %d (Sag kenar)\n", i, lab->gercekGenislik-1);
            }
        }
    }
    
    // Üst kenar (satır 0)
    if (girisCount < 2) {
        for (int j = 0; j < lab->gercekGenislik; j++) {
            if (lab->harita[0][j] == ' ') {
                if (girisCount == 0) {
                    lab->baslangic.x = 0;
                    lab->baslangic.y = j;
                    lab->baslangic.yon = 0;
                    girisCount++;
                    printf("Giris bulundu: Satir 0, Sutun %d (Ust kenar)\n", j);
                } else if (cikisCount == 0) {
                    lab->cikis.x = 0;
                    lab->cikis.y = j;
                    lab->cikis.yon = 0;
                    cikisCount++;
                    printf("Cikis bulundu: Satir 0, Sutun %d (Ust kenar)\n", j);
                }
            }
        }
    }
    
    // Alt kenar (son satır)
    if (girisCount < 2) {
        for (int j = 0; j < lab->gercekGenislik; j++) {
            if (lab->harita[lab->gercekYukseklik-1][j] == ' ') {
                if (girisCount == 0) {
                    lab->baslangic.x = lab->gercekYukseklik - 1;
                    lab->baslangic.y = j;
                    lab->baslangic.yon = 0;
                    girisCount++;
                    printf("Giris bulundu: Satir %d, Sutun %d (Alt kenar)\n", lab->gercekYukseklik-1, j);
                } else if (cikisCount == 0) {
                    lab->cikis.x = lab->gercekYukseklik - 1;
                    lab->cikis.y = j;
                    lab->cikis.yon = 0;
                    cikisCount++;
                    printf("Cikis bulundu: Satir %d, Sutun %d (Alt kenar)\n", lab->gercekYukseklik-1, j);
                }
            }
        }
    }
    
    if (girisCount == 0 || cikisCount == 0) {
        printf("\nHATA: Giris ve/veya cikis bulunamadi!\n");
        printf("Bulunan giris: %d, Bulunan cikis: %d\n", girisCount, cikisCount);
        return 0;
    }
    
    printf("\n>>> TESPIT EDILEN:\n");
    printf("    Giris: Satir %d, Sutun %d\n", lab->baslangic.x, lab->baslangic.y);
    printf("    Cikis: Satir %d, Sutun %d\n", lab->cikis.x, lab->cikis.y);
    
    // Giriş ve çıkışı haritada işaretle
    lab->harita[lab->baslangic.x][lab->baslangic.y] = 'G';
    lab->harita[lab->cikis.x][lab->cikis.y] = 'C';
    
    return 1;
}

int guvenlimi(Labirent* lab, int x, int y) {
    if (x < 0 || x >= lab->gercekYukseklik || y < 0 || y >= lab->gercekGenislik) {
        return 0;
    }
    
    if (lab->orijinalHarita[x][y] == '#') {
        return 0;
    }
    
    if (lab->ziyaretEdildi[x][y]) {
        return 0;
    }
    
    return 1;
}

void ekraniTemizle() {
    system(TEMIZLE);
}

void bekle(int milisaniye) {
    #ifdef _WIN32
        Sleep(milisaniye);
    #else
        usleep(milisaniye * 1000);
    #endif
}

void haritaGoster(Labirent* lab) {
    ekraniTemizle();
    
    printf("==========================================\n");
    printf("   LABIRENT COZUCU - BACKTRACKING\n");
    printf("==========================================\n\n");
    
    for (int i = 0; i < lab->gercekYukseklik; i++) {
        for (int j = 0; j < lab->gercekGenislik; j++) {
            printf("%c", lab->harita[i][j]);
        }
        printf("\n");
    }
    
    printf("\n==========================================\n");
    printf("G = Giris | C = Cikis | + = Dogru Yol\n");
    printf("x = Cikmaz Yol | Adim sayisi: %d\n", getSize(&lab->yol));
    printf("==========================================\n");
}

int cozumBul(Labirent* lab) {
    if (lab->baslangic.x == -1 || lab->cikis.x == -1) {
        printf("HATA: Baslangic veya cikis tanimli degil!\n");
        return 0;
    }
    
    printf("\n==========================================\n");
    printf("COZUM ARANIYOR...\n");
    printf("==========================================\n");
    printf("Algoritma: Backtracking (Stack ile)\n");
    printf("Yonler: Asagi, Sol, Yukari, Sag\n");
    printf("Baslangic: (%d, %d)\n", lab->baslangic.x, lab->baslangic.y);
    printf("Cikis: (%d, %d)\n", lab->cikis.x, lab->cikis.y);
    printf("==========================================\n\n");
    
    bekle(1500);
    
    // Yön deltaları: AŞAĞI(+1,0), SOL(0,-1), YUKARI(-1,0), SAĞ(0,+1)
    int dx[] = {1, 0, -1, 0};
    int dy[] = {0, -1, 0, 1};
    
    push(&lab->yol, lab->baslangic);
    lab->ziyaretEdildi[lab->baslangic.x][lab->baslangic.y] = 1;
    
    while (!isEmpty(&lab->yol)) {
        Pozisyon mevcut = peek(&lab->yol);
        
        // Çıkışa ulaştık mı?
        if (mevcut.x == lab->cikis.x && mevcut.y == lab->cikis.y) {
            // Doğru yolu işaretle - Stack'teki tüm pozisyonları + ile işaretle
            Stack temp;
            stackInit(&temp);
            
            // Stack'i geçici stack'e aktar
            while (!isEmpty(&lab->yol)) {
                Pozisyon p = pop(&lab->yol);
                push(&temp, p);
            }
            
            // Geri yüklerken işaretle
            while (!isEmpty(&temp)) {
                Pozisyon p = pop(&temp);
                if ((p.x != lab->baslangic.x || p.y != lab->baslangic.y) &&
                    (p.x != lab->cikis.x || p.y != lab->cikis.y)) {
                    lab->harita[p.x][p.y] = '+';
                }
                push(&lab->yol, p);
            }
            
            clearStack(&temp);
            
            // Giriş ve çıkışı tekrar işaretle
            lab->harita[lab->baslangic.x][lab->baslangic.y] = 'G';
            lab->harita[lab->cikis.x][lab->cikis.y] = 'C';
            
            haritaGoster(lab);
            printf("\n");
            printf("==========================================\n");
            printf("   *** TEBRIKLER! CIKIS BULUNDU! ***\n");
            printf("==========================================\n");
            printf("Toplam adim sayisi: %d\n", getSize(&lab->yol));
            printf("==========================================\n");
            return 1;
        }
        
        int yonBulundu = 0;
        
        for (int i = mevcut.yon; i < 4; i++) {
            int yeniX = mevcut.x + dx[i];
            int yeniY = mevcut.y + dy[i];
            
            // Çıkışa gidebilir miyiz? (Çıkış ziyaret edilmiş bile olsa gidebilmeliyiz)
            if (yeniX == lab->cikis.x && yeniY == lab->cikis.y) {
                Pozisyon guncel = pop(&lab->yol);
                guncel.yon = i + 1;
                push(&lab->yol, guncel);
                
                Pozisyon yeni;
                yeni.x = yeniX;
                yeni.y = yeniY;
                yeni.yon = 0;
                
                push(&lab->yol, yeni);
                lab->ziyaretEdildi[yeniX][yeniY] = 1;
                
                yonBulundu = 1;
                break;
            }
            
            if (guvenlimi(lab, yeniX, yeniY)) {
                Pozisyon guncel = pop(&lab->yol);
                guncel.yon = i + 1;
                push(&lab->yol, guncel);
                
                Pozisyon yeni;
                yeni.x = yeniX;
                yeni.y = yeniY;
                yeni.yon = 0;
                
                push(&lab->yol, yeni);
                lab->ziyaretEdildi[yeniX][yeniY] = 1;
                
                if ((yeni.x != lab->baslangic.x || yeni.y != lab->baslangic.y) &&
                    (yeni.x != lab->cikis.x || yeni.y != lab->cikis.y)) {
                    lab->harita[yeni.x][yeni.y] = '+';
                }
                
                haritaGoster(lab);
                bekle(30);
                
                yonBulundu = 1;
                break;
            }
        }
        
        if (!yonBulundu) {
            Pozisyon geriyeDon = pop(&lab->yol);
            
            if ((geriyeDon.x != lab->baslangic.x || geriyeDon.y != lab->baslangic.y) &&
                (geriyeDon.x != lab->cikis.x || geriyeDon.y != lab->cikis.y)) {
                lab->harita[geriyeDon.x][geriyeDon.y] = 'x';
            }
            
            haritaGoster(lab);
            bekle(30);
        }
    }
    
    haritaGoster(lab);
    printf("\n");
    printf("==========================================\n");
    printf("   UZGUNUM! CIKIS BULUNAMADI!\n");
    printf("==========================================\n");
    return 0;
}