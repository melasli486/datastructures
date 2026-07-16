#ifndef DINAMIKDIZI_H
#define DINAMIKDIZI_H                           //bunun .cpp dosyasý yok! 
                                                //çünkü bu bir Template (Þablon) sýnýf. Þablonlar sadece .h dosyasýnda tanýmlanýr

#include <iostream>
using namespace std;
                                                //C++'taki hazýr std::vector kütüphanesinin el yapýmý hali
                                                //boyutu doldukça kendini otomatik büyüten dizi
template <typename T>
class DinamikDizi {                             //hazýr vector kullanmak yerine veri yapýsýný manuel kurdum
                                                //dizi dolduðunda (kapasite == boyut), genislet() fonksiyonu ile hafýzada 2 katý yer açýp verileri oraya taþýyorum
private:
    T* veri;                                    //verilerin tutulduðu heap (yýðýn) belleðindeki alanýn baþlangýç adresi asýl dizi burasý
    int kapasite;                               //þu an RAM de ayrýlmýþ toplam yer
    int boyut;                                  //þu an dolu olan yer sayýsý

    void genislet() {
        kapasite = kapasite * 2;
        T* yeniVeri = new T[kapasite];          //yeni ve daha büyük bir yer ayýr
        for (int i = 0; i < boyut; i++) {       //iþlem maliyetlidir (O(N)) bu yüzden her eklemede deðil sadece dizi dolunca yapýlýyo
            yeniVeri[i] = veri[i];
        }
        delete[] veri;
        veri = yeniVeri;
    }

public:
    DinamikDizi() {
        kapasite = 10;
        boyut = 0;
        veri = new T[kapasite];
    }

    DinamikDizi(const DinamikDizi& diger) {
        kapasite = diger.kapasite;
        boyut = diger.boyut;
        veri = new T[kapasite];
        for (int i = 0; i < boyut; i++) veri[i] = diger.veri[i];
    }

    DinamikDizi& operator=(const DinamikDizi& diger) {
        if (this != &diger) {
            delete[] veri;
            kapasite = diger.kapasite;
            boyut = diger.boyut;
            veri = new T[kapasite];
            for (int i = 0; i < boyut; i++) {
                veri[i] = diger.veri[i];
            }
        }
        return *this;
    }

    ~DinamikDizi() {
        if (veri) delete[] veri;                 //nesne yok edilirken örn fonksiyon bittiðinde
                                                 //new ile aldýðýnan belleði delete ile iade etmezsek Memory Leak (Bellek Sýzýntýsý) olur 
                                                 //bilgisayarýn RAM'i þiþer.
    }

    void ekle(T deger) {                            //genellikle O(1) (çok hýzlý) geniþletme gerekirse O(N) olur
        if (boyut == kapasite) genislet();
        veri[boyut++] = deger;
    }

    int getBoyut() const { return boyut; }

    T& operator[](int index) { return veri[index]; }      //bu sýnýfý normal bir dizi gibi kullanmanýzý saðlar
                                                          //dizi.veri[5] yerine direkt dizi[5] yazabilmeniz için
};

#endif

//burada kullanýlan veri yapýsý: dinamik dizi
//neden bu
//eriþim hýzý (random access) : indeks numarasýyla bir veriye ulaþmak(dizi[5]) anýnda gerçekleþir(O(1))
//öðrenci no ile öðrenci bulurken veya listelerken çok hýzlýdýr.
//bellek dostu (cache locality) : veriler bellekte yan yana durur.
//iþlemci verileri okurken sýradaki veriyi tahmin edip önbelleðe (cache) alýr bu da performansý artýrýr.
//sona ekleme kolaylýðý : listenin sonuna eleman eklemek (kapasite dolmadýðý sürece) çok hýzlýdýr.

//Sabit Dizi
//Neden Kullanmadým
//Okulda kaç öðrenci olacaðýný baþtan bilemeyiz.
//1000 desek ve 1001. öðrenci gelse program patlar.
//1000 desek ve sadece 5 öðrenci gelse, 995 kiþilik yer boþuna iþgal edilir   (bellek israfý)

//Baðlý Liste (linked list)
//Dugum* sonraki; mantýðýyla birbirine baðlanan zincir (hash tablosunda kullandýðýn yapý)
//neden ana liste olarak kullanmadým
//eriþim yavaþ : 50. elemana gitmek için baþtan baþlayýp 50 kere sonraki demek zorundasýnýz(O(N)).dinamik dizide ise direkt 50. adrese zýplar
//Bellek Daðýnýklýðý : Veriler belleðin her yerine daðýlýr iþlemci önbelleðini (cache) verimli kullanamaz
//Ekstra Alan : Her veri için fazladan bir pointer (adres) saklamak gerek