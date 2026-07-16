#ifndef OGRENCI_H                               //Dosyanýn sadece bir kere derlenmesini saðlar
#define OGRENCI_H
                                                  //öðrencinin özelliklerini listeler
                                                  //öðrencinin adý numarasý notlarý risk puaný deðiþkenleri burda
#include <string>
#include "DinamikDizi.h"   //notlarý tutmak için

using namespace std;

class Ogrenci {
public: 
    int numara;
    string adSoyad;
    DinamikDizi<int> notlar;  //öðrencinin aldýðý sýnav notlarýný tutan liste
                              //int notlar[10] gibi sabit dizi kullanmadýk.Çünkü öðrencinin 1 notu da olabilir, 20 notu da
                              //DinamikDizi sayesinde not eklendikçe yer otomatik büyür.

    int projeNotu;
    int performansNotu;
    int devamsizlik;
    double riskPuani;
    string durum;
    Ogrenci* sonraki; //hash için kendini gösteren iþaretçi yapýsý
                      //hash tablosunda çakýþma olduðunda kullanýlýr
                      //eðer 105 nolu öðrenci ile 805 nolu öðrenci ayný indekse denk gelirse, bu pointer sayesinde birbirlerine baðlanýp arka arkaya dizilirler linked list mantýðý

    Ogrenci(int _no, string _ad, int _dev);
    Ogrenci();

    void riskHesapla();
};

#endif

//Notlar Ýçin DinamikDizi Kullanýmý
//Bir öðrencinin notlarýný tutmak için DinamikDizi<int> 
//Neden Seçtim
//Esneklik : Dönem baþýnda 0 not varken, dönem sonunda 10 not olabilir.Hafýza israfý yapmaz.
//Eriþim Hýzý : Not ortalamasý hesaplarken notlar[i] diyerek verilere çok hýzlý eriþilir

//Alternatif 1 : Sabit Dizi(int notlar[20])
//Neden Olmaz? Her öðrenci için hafýzada 20 kiþilik yer ayrýlýr.
//Öðrencinin 2 notu varsa 18 kiþilik yer çöp olur(Hafýza Ýsrafý).Eðer 21. sýnav yapýlýrsa program patlar

//Alternatif 2 : Baðlý Liste(LinkedList)
//Neden Olmaz ? Notlar için baðlý liste kullanmak(her not için bir düðüm ve pointer) çok fazla "pointer" maliyeti çýkarýr.
//Bir int 4 byte iken, pointer 8 byte'týr. Sadece 4 byte'lýk notu tutmak için 12 byte harcamak mantýksýzdýr.
//Ayrýca notlar genelde sýralý eriþildiði için dizi(array) iþlemci önbelleði(cache) açýsýndan daha performanslýdýr.


//Ogrenci* sonraki Ýþaretçisi(Baðlý Liste Mantýðý)
//Ogrenci sýnýfýnýn içine bir sonraki pointer'ý koyarak aslýnda öðrenci nesnesini bir Baðlý Liste Düðümü (Node) haline getirdim.
//Neden Seçtim
//Hash Tablosu Çakýþmasý: Hash Tablosu kodunda Ayrý Zincirleme tekniði için bu þarttýr.
//Hash fonksiyonu A ve B için ayný indeksi verirse Hash Tablosu 5. kutuda A'yý tutar. A'nýn sonraki pointerý da B'yi gösterir.Böylece veri kaybolmaz.


//Pointer Kullanmamak
//eðer sonraki pointer'ý koymasaydýn, Hash Tablosunda çakýþma olduðunda diðer öðrenciyi kaydetmek için tabloda boþ yer aramak gerekirdi 
//bu yöntem tablo dolduðunda çok yavaþlar. kullanýlan sonraki (Zincirleme) yöntemi, tablo dolsa bile sonsuz kayýt eklemeye izin verir.