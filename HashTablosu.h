#ifndef HASHTABLOSU_H    //bunlar sadece 1 kez derlemeyi saðlýyo
#define HASHTABLOSU_H

#include "Ogrenci.h"

class HashTablosu {
private:
    static const int TABLO_BOYUTU = 100;   
    Ogrenci* tablo[TABLO_BOYUTU];        //öðrenciler burda tutuluyor.numaralarýna göre hýzlýca bulabilmek için bu ypaýyý kullandýk.
                                        
    int hashFonksiyonu(int no);          //100 kiþilik bir liste (tablo) 

                                          


public:
    HashTablosu();
    void ekle(Ogrenci* ogr);
    Ogrenci* bul(int no);
    void tumOgrencileriGetir(DinamikDizi<Ogrenci*>& liste);
};

#endif