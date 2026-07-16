#ifndef ISLEMKUYRUGU_H                    //Bu dosyanýn projede birden fazla kez include edilmesini ve derleyicinin 
                                          //"Bu sýnýf zaten tanýmlý" hatasý vermesini engeller.
#define ISLEMKUYRUGU_H

#include <string>                         //kuyruðun baþý ve sonu neresi onu tanýmlar
using namespace std;

struct IslemDugum {
    string mesaj;                         //Kuyruðun her bir parçasýný temsil ediyo

                                         

                                          //IslemDugum* sonraki : Kendisinden sonra gelen düðümü gösteren iþaretçi
                                          //Bu sayede veriler bellekte daðýnýk olsa bile birbirine zincirlenir.
    IslemDugum* sonraki;
    IslemDugum(string m);
};

class IslemKuyrugu {   //kuyruk mantýðýný (FIFO - First In First Out) yöneten kontrol mekanizmasý
private:
    IslemDugum* bas; //eleman çýkarma buradan alýnýr
    IslemDugum* son;  //ekleme buraya sýranýn sonuna eklenir
public:
    IslemKuyrugu();
    void ekle(string mesaj);  //sýranýn sonuna ekler
    string cikar();     //sýranýn baþýndan çýkarýr
    bool bosMu();      //kuyruk boþ mu kontrolü
};

#endif


//hangi veri yapýsý
//burada kullanýlan yapý baðlý liste tabanlý kuyruk (linked list implementation of queue).
//mantýk(FIFO - First In First Out) : Ýlk giren ilk çýkar
//neden bu yapý
//Dinamik Büyüme(Sýnýrsýz Kapasite)
//risk analizi yaparken kaç tane riskli öðrenci çýkacaðýný veya kaç tane rapor oluþacaðýný bilemeyiz
//baðlý liste kullandýðýmýz için hafýza(RAM) dolana kadar sonsuz sayýda ekleme yapabiliriz.Önceden 100 veya 1000 gibi bir sýnýr koymamýza gerek kalmaz.
//Hýz(O(1) Performans) 
//Ekleme(Enqueue) : son iþaretçisi sayesinde sýranýn sonuna anýnda ekleriz.
//Çýkarma(Dequeue) : bas iþaretçisi sayesinde sýranýn baþýndan anýnda alýrýz.
//Listeyi taramaya veya elemanlarý kaydýrmaya gerek yoktur.



//Sabit Dizi
//Neden Seçilmedi
//Kapasite Sorunu : 101. veri gelirse program çöker.
//Kaydýrma Maliyeti : Kuyruðun baþýndan(indeks 0) bir eleman çýkarýrsanýz
//geriye kalan 99 elemaný tek tek bir sola kaydýrmanýz gerekir bu iþlem bilgisayarý yorar(O(N) karmaþýklýðý
//Dairesel Dizi ile kaydýrma sorunu çözülse de kapasite sorunu devam eder.

//Alternatif B : Dinamik Dizi std::vector veya DinamikDizi sýnýfý
//Neden Seçilmedi
//Dinamik diziler sona ekleme konusunda çok iyidir ama baþtan silme konusunda kötüdür.
//Kuyruk mantýðýnda sürekli baþtan eleman çýkarýrýz.Dinamik dizide 0. indeks silinirse yine tüm diziyi sola kaydýrmak gerekir.Bu da performans kaybý
