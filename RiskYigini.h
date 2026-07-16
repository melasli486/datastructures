#ifndef RISKYIGINI_H
#define RISKYIGINI_H   //Dosyanýn defalarca derlenmesini önler

#include "Ogrenci.h"

class RiskYigini { //Bu sýnýf risk puanlarýna göre öðrencileri organize edecek
private:
    Ogrenci* yigin[1000]; //Heap aðacýný aslýnda bir Dizi üzerinde tutuyoruz. Aðaç yapýsýný diziye düzleþtirmek Heap'in en büyük numarasý
    int boyut; //Þu an dizinin içinde kaç öðrenci olduðunu takip eder

    int ebeveyn(int i);
    int solCocuk(int i);
    int sagCocuk(int i);             //Bu fonksiyonlar sayesinde pointer kullanmadan aðaçta gezinebiliriz.
    
    void asagiDuzelt(int i);   //En tepedeki öðrenciyi çýkarýnca, bozulan düzeni saðlamak için yeni kökü aþaðý doðru kaydýrýr.
    void yukariDuzelt(int i);  //Yeni öðrenci eklenince (listenin en altýna), babasýndan daha riskliyse yukarý týrmanmasýný saðlar.

public:
    RiskYigini();
    void ekle(Ogrenci* ogr); //Sisteme yeni riskli öðrenci atar (O(log N))
    Ogrenci* cikar();  //EN RÝSKLÝ öðrenciyi çekip alýr (O(log N))
    bool bosMu();   //kontrol
    void temizle(); //sýfýrlama
};

#endif

//Burada kullanýlan yapý : Binary Heap(Max - Heap)
//Amaç: Bir topluluk içindeki En Büyük(veya En Küçük) deðere sahip elemana her zaman en hýzlý þekilde ulaþmak.
//Amaç: Risk Puaný En Yüksek olan öðrenciyi anýnda bulmak
//Neden Heap
//Hýz(Performans)
//En riskli öðrenci her zaman dizinin 0. indeksindedir.Ona ulaþmak O(1) yani anlýktýr.
//Yeni bir öðrenci eklemek veya en riskliyi listeden silmek O(log N) sürede gerçekleþir. 1.000.000 öðrenci olsa bile sadece 20 iþlemde yerine yerleþir.

//Dizi Tabanlý Aðaç(Array based Tree)
//Aðaç yapýsý kurmak için Node * left, Node* right gibi pointerlar kullanýp hafýzayý þiþirmedik.
//Dizinin indekslerini matematiksel formülle yöneterek sanal aðaç kurdum.Bu yöntem bellek dostudur ve çok hýzlý çalýþýr.


//Sýralý Dizi 
//Verileri sürekli risk puanýna göre sýralý tutabilirdik.
//Neden Seçilmedi 
//Ekleme Çok Yavaþ: Yeni bir öðrenci geldiðinde, onu araya sýkýþtýrmak için dizideki diðer herkesi saða kaydýrman gerekir(O(N)). 
//10.000 öðrencide sistem donar.Heap'te kaydýrma yoktur, sadece yer deðiþtirme (swap) vardýr.


//Sýrasýz Dizi
//Öðrencileri geliþine diziye atabilirdik.
//Neden Seçilmedi 
//Bulma Çok Yavaþ: en riskliyi bulurken tüm diziyi tek tek taramak(for döngüsü ile) gerekirdi(O(N)).Her analizde tüm okulu taramak iþlemciyi yorar.


//Binary Search Tree(BST - Ýkili Arama Aðacý)
//Neden Seçilmedi 
//Karmaþýklýk: Pointer yönetimi zordur.
//Dengesizlik: Eðer veriler sýralý gelirse aðaç bir çubuða dönüþür ve yavaþlar(Linked List gibi olur).Heap ise her zaman dengeli(Complete Binary Tree) bir yapýdýr.