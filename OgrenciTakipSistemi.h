#ifndef OGRENCITAKIPSISTEMI_H  //Bu dosyanýn defalarca derlenip hata vermesini engeller.
#define OGRENCITAKIPSISTEMI_H

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip> //yazý formatlama
#include <cstdlib>
                                                               //sistemin hangi parçalardan oluþtuðunu (Hash, Heap, Kuyruk) söylüyo
#include "Araclar.h"
#include "HashTablosu.h"
#include "RiskYigini.h"
#include "IslemKuyrugu.h"

using namespace std;

class OgrenciTakipSistemi {  //tüm veri yapýlarýný yöneten ana patron sýnýfýdýr. main.cpp sadece bu sýnýfý tanýr arkadaki Hash veya Heap karmaþasýný bilmez
private:
    HashTablosu veritabani; //Tüm öðrencilerin kalýcý olarak durduðu ana depo.
    RiskYigini riskYigini; //Sadece analiz yapýlacaðý zaman kullanýlan geçici iþlem alaný.
    IslemKuyrugu islemKuyrugu; //Analiz sonuçlarýný ekrana basmadan önce sýraya dizdiðimiz tampon bölge
    string dosyaAdi; //Verilerin kaydedileceði .txt dosyasýnýn ismini tutar.

public:
    OgrenciTakipSistemi(); //Baþlarken dosyadan verileri yükler.
    ~OgrenciTakipSistemi(); // Kapanýrken verileri dosyaya kaydeder.

    void ogrenciEkle(int no, string ad, int devamsizlik);  //Yeni öðrenciyi Hash Tablosuna ekler.
    void sinavNotuEkle(int no, int notDegeri); //Hash'ten öðrenciyi bulup notunu günceller.
    void projeNotuGuncelle(int no, int puan);
    void performansNotuGuncelle(int no, int puan);
    void riskAnaliziYap(); //Hashteki verileri alýp Heape atar oradan Queue'ya aktarýr.
    void listele(); //Hash tablosundaki herkesi listeler
    void dosyayaKaydet();
    void dosyadanYukle();
};

#endif

//Giriþ: Veriler Hash Tablosunda saklanýr(Hýzlý Eriþim için).

//Ýþlem : Analiz butonuna basýnca veriler Hash'ten kopyalanýp Heap'e atýlýr(Risk sýrasýna dizmek için).

//Çýkýþ : Heap'ten sýrayla çekilen veriler rapor metni haline getirilip Kuyruða atýlýr (Ekrana sýrayla basmak için).





//Hash Tablosu(veritabani)
//Görevi: Ana Depolama.Öðrenci ekleme, bulma ve güncelleme.
//Neden Seçtim
//Hýz: Öðrenci numarasýyla birini aradýðýnda(bul(105)), Hash tablosu bunu anýnda(O(1) sürede) bulur. 10.000 öðrenci de olsa, 10 öðrenci de olsa bulma hýzý deðiþmez.


//Alternatif 
//Dizi / Vektör : Bir öðrenciyi bulmak için tüm listeyi tek tek gezmen gerekirdi(O(N)).Çok yavaþ olurdu.
//Binary Search Tree(BST) : Arama hýzý O(log N) olurdu.Hash kadar hýzlý deðildir ama veriyi her zaman sýralý tutar.
//Bizim sýralý tutma zorunluluðumuz yok(ID'ye göre), sadece hýzlý bulma zorunluluðumuz var.

//Heap / Yýðýn(riskYigini)
//Görevi: Risk Analizi(Önceliklendirme).
//Neden Seçtim
//Öncelik Eriþimi: Bizim amacýmýz en riskli öðrenciyi bulmak. Heap yapýsý, en büyük(veya en küçük) deðere sahip elemaný her zaman en tepede tutar(O(1) eriþim).
//Hash tablosunda veriler karýþýktýr.Heap ise risk puanýna göre otomatik hizaya sokar.


//Alternatif
//Sýralama Algoritmasý: Hash tablosundaki verileri bir diziye alýp QuickSort ile sýralayabilirdik.
//Ancak Heap, veri eklenip çýkarýldýkça dinamik olarak düzeni koruduðu için "Priority Queue" mantýðýna daha uygundur.

//Stack(Yýðýn - LIFO) : Uygun olmazdý.Stack en son gireni verir, en riskliyi deðil.


//Kuyruk(islemKuyrugu)
//Görevi: Raporlama ve Loglama(FIFO - First In First Out).
//Neden Seçtim
//Sýrayý Koruma : Heap'ten en riskli öðrencileri sýrayla çektik (Önce Ahmet, sonra Ayþe...). 
//Bu sýralamayý bozmadan, ekrana yazdýrmadan önce bir yerde bekletmek istedik. Kuyruk, giren veriyi sýrasýný bozmadan saklar.
//Gerçek hayatta yazýcý kuyruklarý veya iþlem loglarý hep Queue ile yapýlýr.


//Alternatif 
//Stack: Eðer Stack kullansaydýk, raporu tersten yazdýrýrdý(En az riskliden en çoða doðru).Bu da istenilen analizin tersi olurdu.
