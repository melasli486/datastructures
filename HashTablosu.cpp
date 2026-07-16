#include "HashTablosu.h"
                                                              //baðlý liste mantýðý var yani ayný indekse denk gelen öðrenciler
                                                              //birbirine sonraki pointerýyla baðlanýyor
int HashTablosu::hashFonksiyonu(int no) {  //10205 gibi büyük bir öðrenci numarasýný, tablomuzun boyutuna (örneðin 101) sýðacak küçük bir indekse (0-100 arasýna) dönüþtürür.
                                           //Mod alma(%) iþlemi kalaný verir.Bu sayede her öðrenci numarasýnýn tabloda bir kutusu olur.
    return no % TABLO_BOYUTU;
}

HashTablosu::HashTablosu() {
    for (int i = 0; i < TABLO_BOYUTU; i++) tablo[i] = NULL; //Tablo oluþturulduðunda tüm kutularý boþaltýr(NULL yapar).
                                                            //C++'ta deðiþkenlerin ilk deðeri rastgeledir (çöp veri). Eðer NULL yapmazsak, 
                                                            // program hafýzada rastgele bir yeri iþaret edip çöker.
}

void HashTablosu::ekle(Ogrenci* ogr) {
    int indis = hashFonksiyonu(ogr->numara);   //1. Hangi kutuya gidecek
    if (tablo[indis] == NULL) {
        tablo[indis] = ogr;  //2. Kutu boþsa direkt koy
    }
    else {  //Kutu doluysa(çakýþma)
        Ogrenci* gecici = tablo[indis];
        while (gecici->sonraki != NULL) {  //Zincirin sonuna git
            gecici = gecici->sonraki;
        }
        gecici->sonraki = ogr;  //En sona ekle
    }
}

Ogrenci* HashTablosu::bul(int no) {
    int indis = hashFonksiyonu(no);  //1. Direkt adrese git
    Ogrenci* gecici = tablo[indis];
    while (gecici != NULL) {
        if (gecici->numara == no) return gecici; //2. Bulduysan döndür
        gecici = gecici->sonraki;  //Bulamadýysan zincirdeki sonrakine bak
    }
    return NULL;  //Yoksa NULL döndür
} 

void HashTablosu::tumOgrencileriGetir(DinamikDizi<Ogrenci*>& liste) {  //Hash Tablosu daðýnýk bir yapýdýr. "Listele" dediðimizde bu daðýnýk veriyi düzgün 
                                                                       //sýralý bir listeye(DinamikDizi) dönüþtürür.
    for (int i = 0; i < TABLO_BOYUTU; i++) {
        Ogrenci* gecici = tablo[i];
        while (gecici != NULL) {
            liste.ekle(gecici);
            gecici = gecici->sonraki;
        }
    }
}

//Neden Hash Tablosu
//Bu projede Hash Tablosu kullanmamýzýn ana sebebi HIZDIR.
//Senaryo : Öðretmen sisteme girdi ve "12345 nolu öðrenciye not gireceðim" dedi.
//Amaç : 12345 nolu öðrenciyi veritabanýnda hemen bulmak

//Hash Tablosunun Avantajý(O(1)) :
//Hash tablosu, "12345" sayýsýný alýr, formüle sokar ve "Bu öðrenci 5. rafta" der.Elini koymuþ gibi bulursun.


//Dizi veya Vektör(Array / Vector)
//Öðrencileri düz bir Ogrenci listesi[1000] içinde tutabilirdik.
//Neden Kullanmadým
//Arama Yavaþlýðý(O(N)): 1000 öðrenci varsa ve aradýðýmýz kiþi en sondaysa, bilgisayarýn 1000 kayýt kontrol etmesi gerekir.Hash Tablosunda bu iþlem 1 kerede biter.
//Silme Zorluðu: Aradan bir öðrenci silerseniz, boþluk kalmasýn diye kalan herkesi sola kaydýrmanýz gerekir.


//Baðlý Liste(Linked List)
//Hash tablosu olmadan sadece Ogrenci* bas; diyerek upuzun bir zincir yapabilirdik.
//Neden Kullanmadým
//Eriþim Çok Yavaþ: 500. sýradaki öðrenciye ulaþmak için ilk 499 kiþinin üzerinden atlamanýz gerekir.
//Random Access(Rastgele Eriþim) yoktur.Hash Tablosu bu zincirleri küçük parçalara bölerek hýzlandýrýr.


//Ýkili Arama Aðacý(Binary Search Tree - BST)
//Öðrencileri numaralarýna göre aðaç yapýsýna dizebilirdik.
//Neden Kullanmadým
//Karmaþýklýk: Aðacý dengeli(balanced) tutmak zordur(AVL veya Red - Black Tree gerekir).
//Hýz Farký: BST'de arama hýzý O(log N)'dir.Yani 1000 kayýt için ortalama 10 adým gerekir.
//Hash Tablosunda ise ortalama O(1) (1 - 2 adým) gerekir.Kimlik no(ID) ile arama yapýlan sistemlerde Hash her zaman en iyi.


//Hash fonksiyonunda bazen iki farklý öðrenci ayný indekse düþer(Çakýþma).
//Çözüm: Ayný indekse düþenleri o indekste bir "zincir" (Linked List) oluþturarak saklarýz.
//Bu yapý doluluk oraný artsa bile sistemin çökmemesini ve esnek kalmasýný saðlar.