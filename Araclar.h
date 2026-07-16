#ifndef ARACLAR_H        //eðer projenin içinde yanlýþlýkla bu dosyayý 2-3 kere include ederse (mesela hem Main hem Ogrenci sýnýfý bunu çaðýrýrsa)
                         //derleyici kafayý yer ve bu kodlarý zaten tanýmladýn hatasý verir 
                         //bu komutlar eðer ARACLAR_H daha önce tanýmlanmadýysa içeri gir tanýmlandýysa bu dosyayý görmezden gel demektir.
#define ARACLAR_H

#include <iostream>
#include <string>
#include <sstream>   //metneCevir fonksiyonunun stringstream yapýsý için lazýmdýr.
#include <windows.h> //renkler için
                                                                ///kod tekrarýný önlemek ve ana dosyalarý kirletmemek için 
                                                                //renk deðiþtirme fonku ve sayýlarý metne çeviren (template) fonku buraya koydum

using namespace std;

//renk fonk
void renk(int kod);

//temp fonksiyonlar header dosyasýnda tanýmlanmalý
template <typename T>            //bu fonksiyonu hem int hem double hem float kullanmak için. templste kullanýlmazsa hepsi için ayrý fonklar yazmak gerekirdi
string metneCevir(T sayi) {      //template fonksiyonlarýn gövdesi .cpp dosyasýna yazýlamaz .h içinde kalmalý
    stringstream ss;             //cout ile ekrana yazý yazýyormuþsun gibi davranýr ama yazýyý ekrana deðil hafýzadaki stringin içine yazar
    ss << sayi;
    return ss.str();             //birikmiþ veriyi saf string olarak geri döndür
}

#endif
