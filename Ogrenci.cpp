#include "Ogrenci.h"                                                                   //risk puaný nasýl hesaplama burda
                                                                                       //formül iþlemi burada yapýlýr.

Ogrenci::Ogrenci(int _no, string _ad, int _dev)
    : numara(_no), adSoyad(_ad), devamsizlik(_dev), riskPuani(0.0), sonraki(NULL) { 
    projeNotu = 0;                                                                  
    performansNotu = 0;
}

Ogrenci::Ogrenci() : numara(0), adSoyad(""), devamsizlik(0), riskPuani(0.0), sonraki(NULL) { ///Yeni bir öðrenci oluþturulduðunda çalýþan kýsým
    projeNotu = 0;                                                                           //Deðiþkenlere ilk deðerlerini atamanýn yoludur.
    performansNotu = 0;                                                                      //sonraki(NULL) atamasý çok önemlidir. Bu öðrenci Hash Tablosuna eklendiðinde, arkasýna baðlý baþka kimse olmadýðýný belirtir. 
                                                                                             //bu yapýlmazsa pointer rastgele bir hafýza adresini gösterir ve program çöker.
}

void Ogrenci::riskHesapla() {
    double sinavOrtalamasi = 0;
    if (notlar.getBoyut() > 0) {
        double toplam = 0;                                       //Eðer hiç sýnav yoksa (boyut 0 ise) bölme iþlemi yapmaz. 
                                                                  //Bilgisayarda bir sayýyý 0'a bölmek programý patlatýr (Crash). Bu if kontrolü bunu engeller.
        for (int i = 0; i < notlar.getBoyut(); i++) toplam += notlar[i];
        sinavOrtalamasi = toplam / notlar.getBoyut();
    }

    double genelOrtalama = 0;

    if (notlar.getBoyut() > 0) {
        genelOrtalama = (sinavOrtalamasi * 0.50) + (projeNotu * 0.25) + (performansNotu * 0.25); //Burasý sistemin "Akýllý" olduðu yerdir. 
                                                                                                 //Dönem baþýnda sýnavlar henüz yapýlmamýþken öðrencinin ortalamasýnýn "0" gözükmesini engelliyor.
                                                                                                 //Sýnav girilmemiþse, eldeki diðer verilerle(Proje / Performans) geçici bir karne çýkarýyor.
    }
    else {
        genelOrtalama = (projeNotu * 0.50) + (performansNotu * 0.50);
    }

    riskPuani = (100.0 - genelOrtalama) * 0.7 + (devamsizlik * 10) * 0.3; 
    if (riskPuani < 0) riskPuani = 0;

    if (devamsizlik > 4) durum = "KRITIK (Devamsizlik)";       //Sayýsal risk puanýný, insanýn anlayacaðý sözel bir etikete(string) çevirir.
                                                               //notlarý 100 bile olsa, devamsizlik > 4 ise direkt "KRITIK" olur.Sistemde en büyük tehdit devamsýzlýktýr.
    else if (riskPuani > 70) durum = "DUSUSTE";
    else if (riskPuani > 40) durum = "DURGUN";
    else durum = "YUKSELISTE";
}

//Veri yapýlarý(Hash, Heap, Queue) veriyi taþýr ve saklar; ancak bu dosya veriyi iþler ve anlamlandýrýr.
//Bir öðrencinin baþarýlý mý, riskli mi yoksa kalmak üzere mi olduðuna karar veren kýsým

//DinamikDizi(Notlar Ýçin)
//Sýnav notlarýný tutmak için DinamikDizi<int> 
//Neden Seçtim
//Esneklik: Öðrenci dönem boyunca 1 sýnava da girebilir, 10 sýnava da.Dinamik dizi hafýzayý ihtiyaca göre büyütür.


//Alternatif : Sabit Dizi(int notlar[20])
//Neden Kullanmadým 20 yer ayýrýrsýn ama 2 sýnav yaparsan 18 yer çöp olur(Hafýza israfý) 21. sýnavda programýn hata verir.


//Alternatif : Baðlý Liste(Linked List)
//Neden Kullanmadým Sadece int tutmak için baðlý liste çok maliyetlidir(Her not için ekstra pointer).
//Ayrýca not ortalamasý hesaplarken diziler iþlemci önbelleðini(cache) daha iyi kullanýr, daha hýzlýdýr.


//string(Durum Ýçin)
//Öðrencinin durumu "YUKSELISTE" gibi metin olarak tutuldu.
//Neden Seçtim
//Konsola yazdýrma(cout) iþlemi sýrasýnda doðrudan ekrana basmak için en pratik yöntemdir.


//Alternatif : enum (Enumeration)
//enum Durum { KRITIK, DUSUSTE... } þeklinde sayýsal kodlar kullanabilirdik.
//Neden Kullanmadým  cout << ogr->durum dediðinde ekranda "KRITIK" yerine "0" yazardý.Bunu tekrar metne çevirmek için switch - case yazmak gerekirdi.string daha pratiktir.