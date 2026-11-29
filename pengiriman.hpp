#pragma once
#include "peta.hpp"
#include "antrean.hpp"

// Dua ruas harus tersedia sebelum courier berangkat.
struct Perjalanan {
    int ambil[Peta::lokasi]{}, antar[Peta::lokasi]{};
    int n = 0, m = 0;
    bool siap() const { return n > 0 && m > 0; }
    int titik(int i) const { return i < n ? ambil[i] : antar[i-n+1]; }
    int langkah() const { return n+m-2; }
};
inline Perjalanan rencanakan(const Peta& p, int posisi, int tujuan, Peta::Jejak* jejak=nullptr) {
    Perjalanan r;
    if (jejak) jejak->jumlah=0;
    r.n = p.cariRuteCourier(posisi,0,r.ambil,jejak);
    if (r.n) r.m = p.cariRuteCourier(0,tujuan,r.antar,jejak);
    return r;
}
inline void serahkan(Antrean& antre, int& posisi) {
    posisi = antre.pertama()->tujuan;
    antre.keluarkan();
}
