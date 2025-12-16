#ifndef LABIRENT_H
#define LABIRENT_H

#include "Stack.h"

#define YUKSEKLIK 50
#define GENISLIK 100

typedef struct {
    char harita[YUKSEKLIK][GENISLIK];
    char orijinalHarita[YUKSEKLIK][GENISLIK];
    int ziyaretEdildi[YUKSEKLIK][GENISLIK];
    Stack yol;
    Pozisyon baslangic;
    Pozisyon cikis;
    int gercekYukseklik;
    int gercekGenislik;
} Labirent;

void labirentInit(Labirent* lab);
int haritaYukle(Labirent* lab, const char* dosya);
int girisVeCikisiBul(Labirent* lab);
int guvenlimi(Labirent* lab, int x, int y);
void haritaGoster(Labirent* lab);
void ekraniTemizle();
void bekle(int milisaniye);
int cozumBul(Labirent* lab);

#endif