#ifndef LABIRENT_HPP
#define LABIRENT_HPP

#include <fstream>
#include <iomanip>
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "Konum.hpp"
#include "Stack.hpp"

#define YUKSEKLIK 20
#define GENISLIK 50

using namespace std;

class Labirent {
public:
    char harita[YUKSEKLIK][GENISLIK];
    int x, y;
    Yon yon;
    Konum bitis;
    Stack<Konum> *yigit;

    Labirent(Konum baslangic, Konum bitis, const char* dosyaAdi = "Harita.txt");
    Konum mevcutKonum();
    bool AdimAt(Konum mevcut, Konum ileri);
    void ayarla(Konum konum, Yon yon);
    bool CikisaGeldimi();
    bool EngelVarmi(Konum konum);
    string Yaz();
    friend ostream& operator<<(ostream& ekran, Labirent& sag);
    ~Labirent();
};

#endif
