#include "OgrenciTakipSistemi.h"

OgrenciTakipSistemi::OgrenciTakipSistemi() {
                                             //Veritabaný dosyasýnýn adýný belirler ve hemen dosyadanYukle fonksiyonunu çaðýrarak önceki verileri RAM'e (Hash Tablosuna) yükler.
    dosyaAdi = "veritabani_v2.txt";

    dosyadanYukle();
}

OgrenciTakipSistemi::~OgrenciTakipSistemi() { //RAM'deki tüm verileri veritabani_v2.txt dosyasýna yazar. Bu sayede veriler kaybolmaz (Persistence).
    dosyayaKaydet();
}

void OgrenciTakipSistemi::ogrenciEkle(int no, string ad, int devamsizlik) {
                                                                       /*Önce Hash tablosuna sorar : "Bu numara var mý?" (Hýzlý kontrol).
                                                                       Yoksa new ile hafýzada yeni yer açar.
                                                                       Hash tablosuna iþaretçiyi(pointer) ekler.*/
    if (veritabani.bul(no) != NULL) {
        renk(12); //kýrmýzý
        cout << "Hata: Bu numarada ogrenci zaten var\n";
        return;
    }
    Ogrenci* yeni = new Ogrenci(no, ad, devamsizlik);
    yeni->riskHesapla();
    veritabani.ekle(yeni);

    renk(10); //yeþil
    cout << "Basarili: " << ad << " eklendi.\n";
}

void OgrenciTakipSistemi::sinavNotuEkle(int no, int notDegeri) {
    Ogrenci* ogr = veritabani.bul(no);
    if (ogr != NULL) {
        ogr->notlar.ekle(notDegeri);
        ogr->riskHesapla();
        renk(10);                                                  //22-66 arasý veritabani.bul(no) ile öðrenciyi bul (O(1) hýzýnda).

                                                                   //Veriyi güncelle.

                                                                  //Kritik Adým : ogr->riskHesapla() çaðýr.Çünkü not deðiþtiyse risk puaný da deðiþmiþtir.Anlýk güncelleme yapýlýr.
        cout << "Sinav notu eklendi.\n";
    }
    else {
        renk(12);
        cout << "Ogrenci bulunamadi!\n";
    }
}

void OgrenciTakipSistemi::projeNotuGuncelle(int no, int puan) {
    Ogrenci* ogr = veritabani.bul(no);
    if (ogr != NULL) {
        ogr->projeNotu = puan;
        ogr->riskHesapla();
        renk(10);
        cout << "Proje notu guncellendi.\n";
    }
    else {
        renk(12);
        cout << "Ogrenci bulunamadi!\n";
    }
}

void OgrenciTakipSistemi::performansNotuGuncelle(int no, int puan) {
    Ogrenci* ogr = veritabani.bul(no);
    if (ogr != NULL) {
        ogr->performansNotu = puan;
        ogr->riskHesapla();
        renk(10);
        cout << "Performans notu guncellendi.\n";
    }
    else {
        renk(12);
        cout << "Ogrenci bulunamadi\n";
    }
}

void OgrenciTakipSistemi::riskAnaliziYap() {
    riskYigini.temizle();                                          //68-99 Veri Akýþý: Hash Tablosu -> Liste -> Heap (Sýralama) -> Kuyruk (Rapor) -> Ekran.
    DinamikDizi<Ogrenci*> liste;
    veritabani.tumOgrencileriGetir(liste);

    cout << "\nAnaliz (Heap Sort)\n";

    for (int i = 0; i < liste.getBoyut(); i++) {
        riskYigini.ekle(liste[i]);
    }

    renk(11); //mavi
    cout << "\n--- OGRENCI BASARI VE RISK ANALIZI (SIRALI) ---\n";

    if (riskYigini.bosMu()) {
        cout << "Kayitli ogrenci yok.\n";
        return;
    }

    while (!riskYigini.bosMu()) {
        Ogrenci* o = riskYigini.cikar();

        // DEÐÝÞÝKLÝK: Buradaki "kilitli ders" hesaplama döngüleri silindi.
        // Artýk sadece öðrencinin adý, risk durumu ve puaný yazdýrýlýyor.

        string kuyrukMesaji = o->adSoyad + " -> Durum: " + o->durum;
        islemKuyrugu.ekle(kuyrukMesaji);

        cout << "OGRENCI: " << left << setw(15) << o->adSoyad
            << " | RISK PUANI: " << (int)o->riskPuani
            << " | " << o->durum << endl;
    }                                                                            //101-115 Hash tablosundaki tüm verileri çeker ve tablo formatýnda ekrana basar.

    cout << "\n--- DETAYLI DURUM RAPORU (Queue) ---\n";
    while (!islemKuyrugu.bosMu()) {
        cout << ">> " << islemKuyrugu.cikar() << endl;
    }
}

void OgrenciTakipSistemi::listele() {
    DinamikDizi<Ogrenci*> liste;
    veritabani.tumOgrencileriGetir(liste);
    renk(14); //sarý
    cout << "\n--- TUM OGRENCILER ---\n";
    cout << left << setw(10) << "NO" << setw(20) << "AD SOYAD"
        << setw(10) << "DEVAM" << setw(10) << "PROJE" << setw(10) << "PERF" << "DURUM\n";
    cout << "----------------------------------------------------------------------\n";
    for (int i = 0; i < liste.getBoyut(); i++) {
        cout << left << setw(10) << liste[i]->numara
            << setw(20) << liste[i]->adSoyad
            << setw(10) << liste[i]->devamsizlik
            << setw(10) << liste[i]->projeNotu
            << setw(10) << liste[i]->performansNotu
            << liste[i]->durum << endl;
    }
}

void OgrenciTakipSistemi::dosyayaKaydet() {
    ofstream dosya(dosyaAdi.c_str());
    if (!dosya.is_open()) return;

    DinamikDizi<Ogrenci*> liste;
    veritabani.tumOgrencileriGetir(liste);

    for (int i = 0; i < liste.getBoyut(); i++) {
        Ogrenci* o = liste[i];
        dosya << o->numara << "|" << o->adSoyad << "|" << o->devamsizlik << "|"
            << o->projeNotu << "|" << o->performansNotu << "|";

        for (int j = 0; j < o->notlar.getBoyut(); j++) {
            dosya << o->notlar[j];
            if (j < o->notlar.getBoyut() - 1) dosya << ",";
        }
        dosya << "\n";
    }
    dosya.close();
    renk(10);
    cout << "[SISTEM] Kaydedildi.\n";
}

void OgrenciTakipSistemi::dosyadanYukle() {
    ifstream dosya(dosyaAdi.c_str());
    if (!dosya.is_open()) return;

    string satir;
    while (getline(dosya, satir)) {
        if (satir.empty()) continue;
        stringstream ss(satir);
        string parca;

        getline(ss, parca, '|'); int no = atoi(parca.c_str());
        string ad; getline(ss, ad, '|');
        getline(ss, parca, '|'); int dev = atoi(parca.c_str());
        getline(ss, parca, '|'); int proje = atoi(parca.c_str());
        getline(ss, parca, '|'); int perf = atoi(parca.c_str());

        Ogrenci* yeni = new Ogrenci(no, ad, dev);
        yeni->projeNotu = proje;
        yeni->performansNotu = perf;

        string notlarKismi;
        if (getline(ss, notlarKismi, '|')) {
            stringstream ss2(notlarKismi);
            string notStr;
            while (getline(ss2, notStr, ',')) {
                if (!notStr.empty()) yeni->notlar.ekle(atoi(notStr.c_str()));
            }
        }
        yeni->riskHesapla();
        veritabani.ekle(yeni);
    }
    dosya.close();
}

//Hash Tablosu(veritabani)
//Kullaným Yeri : ogrenciEkle, bul, guncelle.
//Neden Seçtim HIZ.
//Bir öðrencinin notunu girmek için ID'sini girdiðimizde, 10.000 kayýt arasýndan o kiþiyi O(1) (anýnda) bulmak zorundayýz.


//Alternatif 
//
//Dizi / Vector : Arama hýzý O(N) olurdu(Yavaþ).
//Linked List : Arama hýzý O(N) olurdu(Çok Yavaþ).


//Heap / Yýðýn(riskYigini)
//Kullaným Yeri : riskAnaliziYap.
//
//Neden Seçtik ? ÖNCELÝK SIRALAMASI.
//
//Hash tablosunda veriler karýþýktýr.Bize "En Riskli" olanlar lazým.
//
//Heap yapýsý, içine atýlan verileri otomatik olarak puana göre dizer ve en tepede hep en yüksek riskliyi tutar.Buna Priority Queue mantýðý denir.
//
//Alternatif :
//
//    Sýralama Algoritmasý(QuickSort) : Hash'teki verileri diziye alýp sýralayabilirdik. Ama Heap, veri ekleyip çýkarma konusunda daha dinamiktir.



//kuyruk(islemKuyrugu)
//Kullaným Yeri : riskAnaliziYap içindeki raporlama.
//
//Neden Seçtik ? BUFFER(Tampon) ve FIFO.
//
//Heap'ten çektiðimiz riskli öðrencileri ekrana basarken ayný zamanda bir "Rapor Listesi" oluþturmak istedik.
//
//Kuyruk, verilerin geliþ sýrasýný bozmadan saklar(FIFO - First In First Out).
//
//Alternatif :
//
//    Doðrudan ekrana yazdýrabilirdik(Buffer kullanmadan).Ama gerçek hayatta raporlar genelde bir kuyruða atýlýr ve yazýcýya / log dosyasýna oradan gönderilir.


//Dinamik Dizi(liste)
//Kullaným Yeri : tumOgrencileriGetir fonksiyonunda taþýyýcý olarak.
//
//Neden Seçtik ? TAÞIMA ARACI.
//
//Hash tablosu daðýnýk bir yapýdýr.Oradaki verileri Heap'e aktarmak için geçici bir "Kamyon"a ihtiyacýmýz vardý. Dinamik Dizi bu iþi gördü.



//Depolama: Hash Tablosu(Veritabaný gibi davranýr).
//
//Ýþlem / Analiz : Heap(Ýþlemci gibi davranýr).
//
//Raporlama : Kuyruk(Yazýcý kuyruðu gibi davranýr).
//
//Yönetim : OgrenciTakipSistemi(Tüm bu trafiði yöneten polis).
//
//Eðer tüm bu iþlemleri tek bir veri yapýsýyla(örneðin sadece Dizi ile) yapmaya çalýþsaydýk; hem arama yavaþ olurdu, hem de riskli öðrenciyi bulmak için sürekli sýralama yapmak gerekirdi.Bu haliyle sisteminiz optimize edilmiþ ve profesyonel bir yapýdadýr.