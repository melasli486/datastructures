#include "RiskYigini.h"
                                                                              //sýralama mantýðý burada 
                                                                              //a'nýn puaný büyük mü küçük mü b'den if / else ve döngü kodlarý buradadýr.
int RiskYigini::ebeveyn(int i) { return (i - 1) / 2; }
int RiskYigini::solCocuk(int i) { return (2 * i + 1); }
int RiskYigini::sagCocuk(int i) { return (2 * i + 2); }

void RiskYigini::asagiDuzelt(int i) {
    int enBuyuk = i;
    int sol = solCocuk(i);
    int sag = sagCocuk(i);

    if (sol < boyut && yigin[sol]->riskPuani > yigin[enBuyuk]->riskPuani)
        enBuyuk = sol;
    if (sag < boyut && yigin[sag]->riskPuani > yigin[enBuyuk]->riskPuani)
        enBuyuk = sag;

    if (enBuyuk != i) {
        Ogrenci* temp = yigin[i];
        yigin[i] = yigin[enBuyuk];
        yigin[enBuyuk] = temp;
        asagiDuzelt(enBuyuk);
    }
}

void RiskYigini::yukariDuzelt(int i) {
    while (i != 0 && yigin[ebeveyn(i)]->riskPuani < yigin[i]->riskPuani) {
        Ogrenci* temp = yigin[i];
        yigin[i] = yigin[ebeveyn(i)];
        yigin[ebeveyn(i)] = temp;
        i = ebeveyn(i);
    }
}

RiskYigini::RiskYigini() : boyut(0) {}

void RiskYigini::ekle(Ogrenci* ogr) {
    if (boyut == 1000) return;
    yigin[boyut++] = ogr;
    yukariDuzelt(boyut - 1);
}

Ogrenci* RiskYigini::cikar() {
    if (boyut <= 0) return NULL;
    Ogrenci* kok = yigin[0];
    yigin[0] = yigin[--boyut];
    asagiDuzelt(0);
    return kok;
}

bool RiskYigini::bosMu() { return boyut == 0; }
void RiskYigini::temizle() { boyut = 0; }


//Hangi Veri Yapýsý
//Burada kullanýlan yapý: Max - Heap(Maksimum Öbeði).
//Bir çeþit Priority Queue(Öncelikli Kuyruk) uygulamasýdýr.
//Her düðüm(Baba), kendi çocuklarýndan daha büyük(daha riskli) olmak zorundadýr.Bu sayede En Büyük Eleman her zaman en tepede(yigin[0]) durur.
//
//Neden Heap (Avantajlarý)
//projenin amacý "Risk Analizi" yapmak.Yani sisteme 1000 tane öðrenci girdiðinde, sana "Durumu en acil olan kim?" sorusunun cevabýný hemen vermesi lazým.
//En Riskliyi Bulma Hýzý(O(1)) :
//    Heap yapýsýnda en riskli öðrenci her zaman dizinin 0. indeksindedir.Aramaya gerek yoktur, elini attýðýn an bulursun.
//    Dinamik Sýralama(O(log N)) 
//    Sisteme yeni bir öðrenci eklediðinde veya birini çýkardýðýnda, tüm listeyi baþtan sona sýralamazsýn.Sadece aðacýn yüksekliði kadar(logaritmik) iþlem yaparsýn.Bu çok hýzlýdýr.
//
//
//Alternatifler ve Neden Seçilmedi ?
//    Bu iþi yapmanýn baþka yollarý da vardý ama hiçbiri Heap kadar verimli olmazdý :
//
//Alternatif Sýralý Dizi(Sorted Array)
//Öðrencileri diziye her zaman puan sýrasýna göre dizili kaydederdik.
//Neden Seçilmedi 
//Ekleme Çok Yavaþ: Yeni bir öðrenci geldiðinde(örneðin puaný 50), onu araya sýkýþtýrmak için dizideki diðer herkesi saða kaydýrman gerekir(O(N)). 10.000 öðrencide sistem donar.
//Heap'te kaydýrma yoktur, sadece yer deðiþtirme (swap) vardýr.
//
//Alternatif: Sýrasýz Dizi(Unsorted Array)
//Öðrencileri geliþine diziye atardýk.
//Neden Seçilmedi
//Bulma Çok Yavaþ : "En riskli kim?" dediðinde, tüm diziyi tek tek taraman(for döngüsü ile) gerekirdi(O(N)).Her analizde tüm okulu taramak iþlemciyi yorar.Heap sana cevabý anýnda verir.
//
//Alternatif: Binary Search Tree(BST)
//Neden Seçilmedi 
//Karmaþýklýk : Pointer yönetimi zordur ve Heap kadar bellek dostu deðildir.
//Dengesizlik : Eðer veriler sýralý gelirse aðaç bir çubuða dönüþür ve yavaþlar.Heap ise dizi üzerinde her zaman dengelidir.