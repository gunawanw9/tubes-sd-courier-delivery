#pragma once

class Peta {
public:
    static constexpr int lokasi = 4, jumlahJalur = 5;
    inline static constexpr const char* nama[lokasi] = {"Base", "Mid", "Jungle", "Top"};
    struct Jalur { int a, b; bool buka; };
    Jalur jalur[jumlahJalur] = {
        {0,1,true}, {0,2,true}, {2,1,true}, {1,3,true}, {2,3,true}
    };
private:
    // Setiap entri menyimpan indeks jalur sehingga kedua arah berbagi satu status.
    struct Tetangga { int tujuan, jalurId, berikut; };
    Tetangga daftar[2 * jumlahJalur]{};
    int awal[lokasi], terpakai = 0;
    void sambung(int a, int b, int id) {
        daftar[terpakai] = {b, id, awal[a]};
        awal[a] = terpakai++;
    }
public:
    Peta() {
        for (int& kepala : awal) kepala = -1;
        for (int i = 0; i < jumlahJalur; ++i) {
            sambung(jalur[i].a, jalur[i].b, i);
            sambung(jalur[i].b, jalur[i].a, i);
        }
    }
    template<class Aksi>
    void telusuriTetangga(int u, Aksi aksi) const {
        for (int i = awal[u]; i != -1; i = daftar[i].berikut)
            aksi(daftar[i].tujuan, jalur[daftar[i].jalurId].buka);
    }
    struct Tahap {
        int aktif, tujuan, isi[lokasi], jumlah, parent[lokasi];
    };
    struct Jejak {
        // Setiap ruas mencatat keadaan awal dan paling banyak satu ekspansi per lokasi.
        Tahap tahap[2*(lokasi+1)]{};
        int jumlah = 0;
    };
    // Hasil berisi vertex dari asal sampai tujuan. Panjang nol berarti gagal.
    int cariRuteCourier(int asal, int tujuan, int (&hasil)[lokasi], Jejak* jejak=nullptr) const {
        int parent[lokasi], antre[lokasi], baca = 0, tulis = 0;
        for (int& p : parent) p = -1;
        parent[asal] = asal;
        antre[tulis++] = asal;
        auto catat = [&](int aktif) {
            if (!jejak || jejak->jumlah >= 2*(lokasi+1)) return;
            auto& t = jejak->tahap[jejak->jumlah++];
            for (int i=0;i<lokasi;++i) t.parent[i]=parent[i];
            t.aktif = aktif;
            t.tujuan = tujuan;
            t.jumlah = tulis-baca;
            for (int i=0;i<t.jumlah;++i) t.isi[i]=antre[baca+i];
        };
        catat(-1);
        while (baca < tulis && parent[tujuan] == -1) {
            int u = antre[baca++];
            for (int i = awal[u]; i != -1; i = daftar[i].berikut) {
                const auto& t = daftar[i];
                if (!jalur[t.jalurId].buka || parent[t.tujuan] != -1) continue;
                // Tandai saat masuk antrean agar setiap lokasi masuk sekali.
                parent[t.tujuan] = u;
                antre[tulis++] = t.tujuan;
            }
            catat(u);
        }
        if (parent[tujuan] == -1) return 0;
        int balik[lokasi], panjang = 0;
        for (int u = tujuan; ; u = parent[u]) {
            balik[panjang++] = u;
            if (u == asal) break;
        }
        for (int i = 0; i < panjang; ++i) hasil[i] = balik[panjang-1-i];
        return panjang;
    }
};
