#include "Labirent.hpp"
#include <string>

int main(int argc, char* argv[]) {
    string haritaDosyasi = "Harita.txt";

    // 1. Komut satirindan parametre verilmis mi kontrol et (orn: ./bin/Labirent Harita2.txt)
    if (argc > 1) {
        haritaDosyasi = argv[1];
    } else if (getenv("FAST_TEST") == NULL) {
        // 2. Parametre verilmemisse kullaniciya konsolda secim menusu goster
        cout << "===========================================" << endl;
        cout << "       LABIRENT OYUNU: HARITA SECIMI       " << endl;
        cout << "===========================================" << endl;
        cout << " [1] Harita 1 (SUBU Haritasi - Harita.txt)" << endl;
        cout << " [2] Harita 2 (Harita2.txt)" << endl;
        cout << " [3] Farkli bir dosya adi gir..." << endl;
        cout << "Seciminiz (1/2/3) [Varsayilan: 1]: ";
        
        string secim;
        getline(cin, secim);
        if (secim == "2") {
            haritaDosyasi = "Harita2.txt";
        } else if (secim == "3") {
            cout << "Harita dosya adini giriniz: ";
            getline(cin, haritaDosyasi);
        } else {
            haritaDosyasi = "Harita.txt";
        }
    }

    Labirent *labirent = new Labirent(Konum(0, 19), Konum(19, 6), haritaDosyasi.c_str());

    labirent->yigit->push(Konum(0, 19, ASAGI));
    labirent->ayarla(Konum(0, 19, ASAGI).Asagi(), ASAGI);

    while (!labirent->CikisaGeldimi()) {
        int denemeYonSayisi = 1;
        Konum oncekiKonum = labirent->yigit->top();
        Konum mevcutKonum = labirent->mevcutKonum();

        Konum ileri = mevcutKonum.AyniYon();

        if (!labirent->AdimAt(mevcutKonum, ileri)) {
            int i = 0;
            bool sonuc = false;
            Konum yeni = mevcutKonum;
            while (!sonuc && denemeYonSayisi < 5) {
                yeni = mevcutKonum.SaatYonu((Yon)((mevcutKonum.yon + i) % 4));

                i++;
                denemeYonSayisi++;
                if (yeni.yon == mevcutKonum.TersYon()) {
                    sonuc = false;
                } else {
                    sonuc = labirent->AdimAt(mevcutKonum, yeni);
                }
            }
            if (denemeYonSayisi == 5) {
                labirent->ayarla(oncekiKonum, oncekiKonum.TersYon());
                labirent->yigit->pop();
            }
        }
    }

    cout << "CIKISA GELINDI" << endl;

    if (getenv("FAST_TEST") == NULL) {
        cout << "\nProgrami kapatmak icin Enter tusuna basiniz...";
        cin.get();
    }

    delete labirent;
    return 0;
}
