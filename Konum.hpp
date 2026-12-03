#ifndef KONUM_HPP
#define KONUM_HPP

typedef enum {
    ASAGI, SOL, YUKARI, SAG
} Yon;

struct Konum {
    int x, y;
    Yon yon;

    Konum(int x, int y, Yon yon);
    Konum(int x, int y);
    Konum();

    Konum AyniYon();
    Konum SaatYonu(Yon y);
    Konum Asagi();
    Konum Sol();
    Konum Yukari();
    Konum Sag();
    Yon TersYon();
};

#endif
