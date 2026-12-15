#pragma once
#include "antrean.hpp"
#include "pengiriman.hpp"
#include <iostream>

struct AkhirInput {};

class Edukasi {
    bool otomatis = false;
    int nomor = 0;
    void judul(const char* nama) {
        std::cout << "\n--- Langkah " << ++nomor << " | " << nama << " ---\n";
    }
    void jeda() {
        if (otomatis) return;
        for (;;) {
            std::cout << "[Enter] lanjut  [a] otomatis sampai menu  [q] keluar > ";
            std::string s;
            if (!std::getline(std::cin,s) || s=="q" || s=="Q") throw AkhirInput{};
            if (s.empty()) break;
            if (s=="a" || s=="A") { otomatis=true; break; }
        }
        std::cout << '\n';
    }
    void isi(const Antrean& q) const {
        int n=0;
        q.telusuri([&](const Pesanan& x) {
            ++n;
            std::cout << "  #" << x.id << "  " << x.hero << " | " << x.item
                      << " | " << Peta::nama[x.tujuan];
            if (&x==q.pertama()) std::cout << "  FRONT";
            if (&x==q.terakhir()) std::cout << "  REAR";
            std::cout << '\n';
        });
        if (!n) std::cout << "  Antrean kosong. FRONT = REAR = nullptr\n";
        std::cout << "Jumlah pesanan = " << n << '\n';
    }
    void ruas(const Peta& p, const Peta::Jejak& j, int& k, const char* fase,
              const int* rute, int n) {
        const auto& awal=j.tahap[k++];
        const auto& nama=Peta::nama;
        int asal=awal.isi[0], tujuan=awal.tujuan;
        judul(fase);
        std::cout << nama[asal] << " -> " << nama[tujuan]
                  << " | BFS mencari jumlah edge paling sedikit.\n"
                  << "ENQUEUE " << nama[asal] << " sebagai akar. Queue BFS = ["
                  << nama[asal] << "]\nVisited = {" << nama[asal] << "}. Lokasi ditandai saat masuk antrean.\n";
        jeda();
        int iterasi=0;
        while (k<j.jumlah && j.tahap[k].aktif!=-1) {
            const auto& t=j.tahap[k++];
            int u=t.aktif;
            judul("BFS | Periksa tetangga");
            std::cout << "Iterasi " << ++iterasi << " | DEQUEUE " << nama[u]
                      << " dari Queue BFS\n";
            // Peta tidak berubah antara perencanaan dan penayangan jejak.
            p.telusuriTetangga(u,[&](int v, bool buka) {
                std::cout << "  " << nama[u] << " -> " << nama[v];
                if (!buka) std::cout << " | tertutup, lewati";
                else if (t.parent[v]!=u) std::cout << " | sudah dikunjungi, lewati";
                else std::cout << " | ENQUEUE " << nama[v] << ", parent["
                               << nama[v] << "] = " << nama[u];
                std::cout << '\n';
            });
            std::cout << "Queue BFS = [";
            for (int i=0;i<t.jumlah;++i) std::cout << (i?", ":"") << nama[t.isi[i]];
            std::cout << "]\nVisited = {";
            bool koma=false;
            for (int v=0;v<Peta::lokasi;++v) if (t.parent[v]!=-1) {
                std::cout << (koma?", ":"") << nama[v];
                koma=true;
            }
            std::cout << "}\n";
            if (t.parent[tujuan]!=-1)
                std::cout << "Tujuan ditemukan. Simpul yang tersisa tidak perlu diperiksa.\n";
            jeda();
        }
        judul("BFS | Hasil pencarian");
        if (!n) std::cout << "Queue BFS habis. Tujuan tidak terjangkau.\n";
        else {
            if (n==1) std::cout << "Asal sama dengan tujuan. Kurir tidak perlu bergerak.\n";
            std::cout << "Telusuri parent dari tujuan: ";
            for (int i=n-1;i>=0;--i) std::cout << (i==n-1?"":" -> ") << nama[rute[i]];
            std::cout << "\nRute terpendek: ";
            for (int i=0;i<n;++i) std::cout << (i?" -> ":"") << nama[rute[i]];
            std::cout << " | " << n-1 << " edge\n";
        }
        jeda();
    }
public:
    void kembaliKeMenu() { otomatis=false; }
    void antrean(const Antrean& q, const char* aksi, const char* alasan) {
        judul(aksi);
        std::cout << alasan << '\n';
        isi(q);
        jeda();
    }
    void graf(const Peta& p) {
        judul("GRAPH | Adjacency list");
        std::cout << "Vertex = lokasi. Edge = jalan dua arah dengan bobot yang sama.\n";
        for (int u=0;u<Peta::lokasi;++u) {
            std::cout << "  " << Peta::nama[u] << " ->";
            p.telusuriTetangga(u,[](int v, bool buka) {
                std::cout << " " << Peta::nama[v] << (buka?"(buka)":"(tutup)");
            });
            std::cout << '\n';
        }
        std::cout << "BFS memeriksa tetangga dari kiri ke kanan dan melewati jalan tertutup.\n";
        jeda();
    }
    void perjalanan(const Peta& p, const Peta::Jejak& j, const Perjalanan& r) {
        int k=0;
        ruas(p,j,k,"BFS | Ambil item di Base",r.ambil,r.n);
        if (r.n) ruas(p,j,k,"BFS | Antar item ke hero",r.antar,r.m);
        else std::cout << "Kurir tidak bisa ke Base. Pencarian rute antar dilewati.\n";
    }
};
