#include <stdio.h>
#include <stdlib.h>
#include "Labirent.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    printf("==========================================\n");
    printf("   LABIRENT COZUCU - BACKTRACKING\n");
    printf("==========================================\n");
    printf("   Veri Yapilari ve Algoritmalar\n");
    printf("   Stack (Yigit) Uygulamasi\n");
    printf("==========================================\n\n");
    
    Labirent labirent;
    labirentInit(&labirent);
    
    printf("Harita yukleniyor...\n");
    if (!haritaYukle(&labirent, "Harita.txt")) {
        printf("\nProgram sonlandiriliyor...\n");
        return 1;
    }
    
    printf("\n");
    
    // Giriş ve çıkışı otomatik bul
    if (!girisVeCikisiBul(&labirent)) {
        printf("\nProgram sonlandiriliyor...\n");
        return 1;
    }
    
    printf("\n");
    printf("==========================================\n");
    printf("ALGORITMA BILGISI:\n");
    printf("- Stack (Yigit) veri yapisi kullanilir\n");
    printf("- Backtracking yontemi ile cozum aranir\n");
    printf("- 4 yon denenir: Asagi, Sol, Yukari, Sag\n");
    printf("- Cikmaz sokakta geri donulur (x ile isaretlenir)\n");
    printf("- Dogru yol + ile isaretlenir\n");
    printf("==========================================\n\n");
    
    printf("Baslamak icin ENTER'a basin...");
    getchar();
    
    haritaGoster(&labirent);
    printf("\nCozum araniyor...\n");
    printf("2 saniye sonra baslanacak...\n");
    
    #ifdef _WIN32
        Sleep(2000);
    #else
        sleep(2);
    #endif
    
    int sonuc = cozumBul(&labirent);
    
    printf("\n");
    if (sonuc) {
        printf("Program basariyla tamamlandi!\n");
    } else {
        printf("Cozum bulunamadi.\n");
    }
    
    clearStack(&labirent.yol);
    
    printf("\nCikmak icin ENTER'a basin...");
    getchar();
    
    return 0;
}