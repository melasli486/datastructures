#include <iostream>
#include <string>
#include "Araclar.h"                                               
#include "OgrenciTakipSistemi.h"                 //main fonksiyonu Hash Tablosunu, Heap'i veya Kuyruðu tanýmaz. Sadece bunlarý yöneten "Sistem" sýnýfýný tanýr.        
                                                                   

using namespace std;

int main() {
    SetConsoleTitleA("Ogrenci Takip Sistemi");
    OgrenciTakipSistemi sistem;                   //RAM'de Hash Tablosu için yer ayrýlýr.
                                                  //Heap(Risk Yýðýný) hazýrlanýr
                                                  //Dosyadaki(veritabani_v2.txt) veriler okunup RAM'e yüklenir.
    int secim;

    while (true) { //kullanýcý çýkýþ diyene kadar sistemde
        renk(11); //mavi
        cout << "\n======================================\n";
        cout << "   AKILLI OGRENCI BASARI SISTEMI\n";
        cout << "======================================\n";
        renk(15); //beyaz
        cout << "1. Ogrenci Ekle\n";
        cout << "2. Not ve Performans Islemleri\n";
        cout << "3. Risk Analizi (Heap & Queue)\n";
        cout << "4. Listele\n";
        cout << "5. Cikis\n";
        cout << "Seciminiz: ";

        cin >> secim;

        if (cin.fail()) {                         //Kullanýcý sayý girmesi gereken yere harf girerse (örn: "a"), cin hata moduna geçer ve sonsuz döngüye girer. 
                                                  //Bu kod, cin'i tamir eder ve hatalý giriþi temizler. Çok önemli bir güvenlik önlemidir.
            cin.clear();
            cin.ignore(1000, '\n');
            secim = -1;
        }

        switch (secim) {
        case 1: {
            int no, dev;
            string ad;
            cout << "Ogrenci No: "; cin >> no;
            cin.ignore();
            cout << "Ad Soyad: ";
            getline(cin, ad);
            cout << "Devamsizlik: "; cin >> dev;
            sistem.ogrenciEkle(no, ad, dev);  //çaðrýldýðýnda, arka planda Hash Tablosu devreye girer.
            break;
        }
        case 2: {
            int no;
            cout << "Islem yapilacak Ogrenci No: "; cin >> no;

            int altSecim = 0;
            while (true) {
                cout << "\n   --- Not Islemleri (" << no << ") ---\n";
                cout << "   1. Sinav Notu Ekle\n";
                cout << "   2. Proje Notu Guncelle\n";
                cout << "   3. Performans Notu Guncelle\n";
                cout << "   4. Ana Menuye Don\n";
                cout << "   Secim: ";
                cin >> altSecim;

                if (altSecim == 4) break;

                if (altSecim == 1) {
                    int notDegeri;
                    cout << "   Sinav Notu: "; cin >> notDegeri;
                    sistem.sinavNotuEkle(no, notDegeri);
                }
                else if (altSecim == 2) {
                    int proje;
                    cout << "   Proje Notu: "; cin >> proje;
                    sistem.projeNotuGuncelle(no, proje);
                }
                else if (altSecim == 3) {
                    int perf;
                    cout << "   Performans Notu: "; cin >> perf;
                    sistem.performansNotuGuncelle(no, perf);
                }
                else {
                    cout << "   Gecersiz secim\n";
                }
            }
            break;
        }
        case 3:
            sistem.riskAnaliziYap();  //çalýþtýðýnda: Veriler Hash'ten çekilir.
                                      //Heap(Yýðýn) yapýsýna atýlýr(Sýralama).
                                      //Sonuçlar Queue(Kuyruk) yapýsýna atýlýr.
                                      //Ekrana basýlýr.
            break;
        case 4:
            sistem.listele();         //Hash tablosundaki verileri düz liste haline getirip basar
            break;
        case 5:
            cout << "Cikis yapiliyor\n";
            return 0;
        default:
            cout << "Gecersiz secim\n";
        }
    }
}

//Motorun nasýl çalýþtýðýný(Veri Yapýlarý) bilmez.
//Sadece "Hýzlan" (Ekle), "Yavaþla" (Sil), "Rapor Ver" (Risk Analizi) emirlerini verir.
//Kullanýcý ile sistem arasýndaki köprüdür.

//Bu yapý sayesinde, Hash Tablosunu silip yerine baþka bir yapý koysanýz bile, main.cpp dosyasýnda tek bir satýr deðiþtirmenize gerek kalmaz.
//Bu da Gevþek Baðlýlýk denilen yazýlým özelliðidir.