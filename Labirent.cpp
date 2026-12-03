#include "Labirent.hpp"
#include <sstream>

char YonChr[] = {31, 17, 30, 16}; // ASAGI, SOLA, YUKARI, SAG (Yönerge uyumluluğu için)
const char* YonSembol[] = {"\xE2\x96\xBC", "\xE2\x97\x84", "\xE2\x96\xB2", "\xE2\x96\xBA"}; // ▼, ◄, ▲, ► (UTF-8)

Labirent::Labirent(Konum baslangic, Konum bitis, const char* dosyaAdi) {
    #ifdef _WIN32
    // Windows PowerShell / Terminal'de ASCII 31, 17, 30, 16 kontrol karakterlerinin
    // yutulup satırı 1 birim sola kaydırmasını önlemek için UTF-8 (65001) aktif edilir:
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    // Yanıp sönen metin imlecini gizle (temiz animasyon için)
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    if (GetConsoleCursorInfo(hOut, &cursorInfo)) {
        cursorInfo.bVisible = FALSE;
        SetConsoleCursorInfo(hOut, &cursorInfo);
    }
    system("cls");
    #else
    if (getenv("NO_CLEAR") == NULL) {
        system("clear");
    }
    #endif

    // Harita dizisini başlangıçta boşluklarla temizle
    for (int i = 0; i < YUKSEKLIK; i++) {
        for (int j = 0; j < GENISLIK; j++) {
            harita[i][j] = ' ';
        }
    }

    FILE* fp = fopen(dosyaAdi, "r");
    if (fp == NULL) {
        cerr << "HATA: " << dosyaAdi << " dosyasi acilamadi!" << endl;
        exit(1);
    }

    int karakter = 0;
    int satir = 0, sutun = 0;
    x = baslangic.x;
    y = baslangic.y;
    this->bitis = bitis;
    yon = ASAGI;
    yigit = new Stack<Konum>();
    yigit->push(Konum(-1, -1, yon));

    while ((karakter = getc(fp)) != EOF) {
        if (karakter == '\n') {
            satir++;
            sutun = 0;
        } else if (karakter == '\r') {
            continue;
        } else {
            if (satir < YUKSEKLIK && sutun < GENISLIK) {
                harita[satir][sutun] = (char)karakter;
                sutun++;
            }
        }
    }
    fclose(fp);
}

Konum Labirent::mevcutKonum() {
    return Konum(x, y, yon);
}

bool Labirent::AdimAt(Konum mevcut, Konum ileri) {
    if (!EngelVarmi(ileri)) {
        yigit->push(mevcut);
        ayarla(ileri, ileri.yon);
        return true;
    }
    return false;
}

void Labirent::ayarla(Konum konum, Yon yon) {
    #ifdef _WIN32
    // Ekranı her adımda silip yeniden oluşturmak yerine imleci (0,0) başlangıç
    // koordinatına taşıyarak titremeyi (flicker) tamamen ortadan kaldırıyoruz:
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord = {0, 0};
    SetConsoleCursorPosition(hOut, coord);
    #else
    if (getenv("NO_CLEAR") == NULL) {
        cout << "\033[H";
    }
    #endif

    this->x = konum.x;
    this->y = konum.y;
    this->yon = yon;
    harita[konum.x][konum.y] = '-';
    cout << Yaz() << flush;

    #ifdef _WIN32
    Sleep(85); // Adımların gözle rahatça takip edilebilmesi için ideal hız (85 ms)
    #else
    if (getenv("FAST_TEST") == NULL) {
        usleep(85000);
    }
    #endif
}

bool Labirent::CikisaGeldimi() {
    return x == bitis.x && y == bitis.y;
}

bool Labirent::EngelVarmi(Konum konum) {
    if (konum.x >= YUKSEKLIK || konum.x < 0 || konum.y >= GENISLIK || konum.y < 0)
        return true;
    return harita[konum.x][konum.y] == '#' || harita[konum.x][konum.y] == '-';
}

string Labirent::Yaz() {
    stringstream ss;
    for (int satir = 0; satir < YUKSEKLIK; satir++) {
        for (int sutun = 0; sutun < GENISLIK; sutun++) {
            if (x == satir && y == sutun) {
                ss << YonSembol[yon];
            } else {
                if (harita[satir][sutun] == '-')
                    ss << ' ';
                else
                    ss << harita[satir][sutun];
            }
        }
        ss << "\n";
    }
    return ss.str();
}

ostream& operator<<(ostream& ekran, Labirent& sag) {
    ekran << sag.Yaz();
    return ekran;
}

Labirent::~Labirent() {
    #ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    if (GetConsoleCursorInfo(hOut, &cursorInfo)) {
        cursorInfo.bVisible = TRUE;
        SetConsoleCursorInfo(hOut, &cursorInfo);
    }
    #endif
    delete yigit;
}
