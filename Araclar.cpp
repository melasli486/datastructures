#include "Araclar.h"

// 10 yesil, 12 kirmizi, 14 sari, 11 mavi, 15 beyaz
void renk(int kod) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), kod); //Bu ekranýn yazý yazma fýrçasýný kod rengine ayarla der //siyah konsol ekranýnýn kimliðini ver
} 