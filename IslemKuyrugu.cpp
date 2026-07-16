#include "IslemKuyrugu.h"

IslemDugum::IslemDugum(string m) : mesaj(m), sonraki(NULL) {}  //mesaj(m): Gelen mesajý düðüme yükler. //sonraki(NULL): düðümün arkasý þimdilik boþ, kimseye baðlý deðil.

IslemKuyrugu::IslemKuyrugu() : bas(NULL), son(NULL) {}   //Kuyruk ilk yaratýldýðýnda çalýþýr.

void IslemKuyrugu::ekle(string mesaj) {
    IslemDugum* yeni = new IslemDugum(mesaj);
    if (son == NULL) {
        bas = son = yeni;                       //sýraya yeni biri geldiðinde, onu sýranýn en arkasýndaki kiþinin arkasýna koyarýz (son->sonraki = yeni)
                                                //artýk sýra sonu o kiþi olur (son = yeni).
        return;
    }
    son->sonraki = yeni;
    son = yeni;     //son iþaretçisi sayesinde sýranýn uzunluðu 1 milyon da olsa, ekleme iþlemi anlýktýr (O(1)). Sýrayý gezmeye gerek yok
}

string IslemKuyrugu::cikar() {
    if (bas == NULL) return "";
    IslemDugum* silinecek = bas;                     //Sýranýn en baþýndaki (bas) kiþi alýnýr, iþi görülür ve gönderilir. Arkasýndaki kiþi yeni baþ olur.
                                                     //Hýz: Bu da anlýktýr(O(1)).Sadece pointer deðiþir, kaydýrma yapýlmaz.
    string mesaj = silinecek->mesaj;
    bas = bas->sonraki;
    if (bas == NULL) son = NULL;
    delete silinecek;
    return mesaj;
}

bool IslemKuyrugu::bosMu() { return bas == NULL; }

//Burada kullanýlan yapý : Baðlý Liste Tabanlý Kuyruk
//Bu yöntem, verilerin bellekte daðýnýk bloklar halinde durduðu ama pointerlarla birbirine zincirlendiði bir yapýdýr.

//Neden Bu Yapýyý Seçtik ? (Avantajlarý)
//Dinamik Büyüme(Sýnýrsýz Kapasite) :


//Bu yapý, bilgisayarýn RAM'i dolana kadar sonsuz veri alabilir. "Dizi doldu, program çöktü" hatasý almazsýn.
//Kaydýrma Yok:
//Kuyruk yapýsýnda sürekli baþtan silme iþlemi yaparýz.
//Eðer Dizi(Array) kullansaydýk, en baþtaki elemaný silince geriye kalan 999 elemaný tek tek bir sola kaydýrmamýz gerekirdi.Bu iþlemciyi çok yorar.
//Baðlý listede sadece bas = bas->sonraki diyerek pointer'ý kaydýrýrýz. Veriler yerinden kýpýrdamaz. Bu çok daha hýzlýdýr.


//Dizi(Array) veya Vektör
//string kuyruk[100]; gibi.
//Neden Kullanmadým
//Kapasite Sýnýrý : 101. eleman geldiðinde patlar.
//Yavaþ Silme: Baþtan eleman silmek(Dequeue) dizilerde çok maliyetlidir(O(N)).Tüm diziyi sola kaydýrmak gerekir.
//Not: "Circular Queue" (Dairesel Kuyruk) ile kaydýrma sorunu çözülse de kapasite sorunu devam eder.



//Yýðýn(Stack)
//Neden Kullanmadým
//Stack, LIFO(Last In First Out) mantýðýyla çalýþýr.Yani en son eklenen raporu ilk yazdýrýr.
//Biz raporlarýn oluþma sýrasýna göre(Kronolojik) yazýlmasýný istiyoruz(FIFO).Bu yüzden Stack mantýken yanlýþtýr.