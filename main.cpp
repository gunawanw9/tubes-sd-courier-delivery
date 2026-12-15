#include "edukasi.hpp"
#include "antrean.hpp"
#include "pengiriman.hpp"
#include <iostream>
#include <sstream>
#include <unistd.h>

using std::cout;
using std::string;

string teks(const char* prompt) {
    string baris;
    for (;;) {
        cout << prompt;
        if (!std::getline(std::cin, baris)) throw AkhirInput{};
        if (baris.find_first_not_of(" \t\r") != string::npos) return baris;
        cout << "Isian masih kosong.\n";
    }
}

int angka(const char* prompt, int min, int maks) {
    for (;;) {
        std::istringstream input(teks(prompt));
        int n;
        char sisa;
        if (input >> n && !(input >> sisa) && n >= min && n <= maks) return n;
        cout << "Masukkan angka " << min << " sampai " << maks << ".\n";
    }
}

void tampilPeta(const Peta& p) {
    int id = 1;
    for (const auto& j : p.jalur)
        cout << id++ << ". " << Peta::nama[j.a] << " <-> " << Peta::nama[j.b]
             << (j.buka ? " [buka]\n" : " [tutup]\n");
}

void tampilRute(const int* rute, int panjang) {
    for (int i = 0; i < panjang; ++i)
        cout << (i ? " -> " : "") << Peta::nama[rute[i]];
    cout << '\n';
}

void prosesPengiriman(const Peta& p, Antrean& antre, int& posisi, Edukasi* edu) {
    const Pesanan* pesanan = antre.pertama();
    if (edu) edu->antrean(antre,"QUEUE | PEEK",pesanan ?
        "FIFO memilih FRONT tanpa menghapusnya. Queue BFS hanya menyimpan lokasi." :
        "Tidak ada pesanan. BFS tidak dijalankan.");
    if (!pesanan) {
        cout << "Antrean kosong.\n";
        return;
    }
    // Periksa dua ruas sebelum mengubah posisi atau mengeluarkan pesanan.
    Peta::Jejak j;
    auto r = rencanakan(p,posisi,pesanan->tujuan,edu ? &j : nullptr);
    if (edu) edu->perjalanan(p,j,r);
    if (!r.siap()) {
        cout << "Tertunda #" << pesanan->id << ". Jalur terputus: "
             << (!r.n ? Peta::nama[posisi] : "Base") << " -> "
             << (!r.n ? "Base" : Peta::nama[pesanan->tujuan]) << '\n';
        if (edu) edu->antrean(antre,"QUEUE | TERTUNDA",
            "Tidak ada DEQUEUE pesanan. Posisi kurir dan urutan tetap.");
        return;
    }
    cout << "Ambil: "; tampilRute(r.ambil,r.n);
    cout << "Antar: "; tampilRute(r.antar,r.m);
    cout << "Terkirim #" << pesanan->id << ": " << pesanan->item
         << " untuk " << pesanan->hero << " di " << Peta::nama[pesanan->tujuan] << '\n';
    if (edu) cout << "Total perjalanan = " << r.langkah() << " edge.\n";
    serahkan(antre,posisi);
    if (edu) edu->antrean(antre,"QUEUE | DEQUEUE",
        "Item diterima. Node FRONT dihapus. Jika antrean habis, kedua ujung kosong.");
}

// Angka pada ruas sesuai dengan nomor jalur di menu 4.
void dasbor(const Peta& p, int posisi, const Antrean& antre, int target) {
    const bool warna = isatty(STDOUT_FILENO);
    auto titik = [&](int id) {
        return string(posisi == id ? "● " : "○ ") + Peta::nama[id];
    };
    auto ruas = [&](int id) {
        return string(p.jalur[id-1].buka ? "[" : "×") +
               std::to_string(id) + (p.jalur[id-1].buka ? "]" : "×");
    };
    cout << (warna ? "\033[1;36m" : "") << "\nCOURIER DELIVERY   /   PETA ARENA"
         << (warna ? "\033[0m" : "") << "\n\n"
         << "   " << titik(0) << " ───" << ruas(1) << "─── " << titik(1) << "\n"
         << "      │                 │  ╲\n"
         << "     " << ruas(2) << "               " << ruas(3) << "  " << ruas(4) << "\n"
         << "      │                 │      ╲\n"
         << "      └──────────── " << titik(2) << " ─" << ruas(5) << "─ " << titik(3) << "\n"
         << "\n● courier   [n] jalur terbuka   ×n× jalur tertutup\n";
    if (const auto* x = antre.pertama())
        cout << "Berikutnya: #" << x->id << "  " << x->item << " untuk " << x->hero
             << " di " << Peta::nama[x->tujuan] << "\n";
    if (target) cout << "Misi: antar Boots ke Axe, lalu Staff ke Lina.\n";
}

int main() {
    Peta peta;
    Antrean antre;
    int posisi = 0, id = 1;
    try {
        cout << "1. Main misi pertama (dua pesanan siap)\n2. Simulasi bebas\n"
                "3. Mode Edukasi Queue & Graph (langkah demi langkah)\n0. Keluar\n";
        int target = 0;
        int mode=angka("Mode: ",0,3);
        if (!mode) return 0;
        Edukasi panduan;
        Edukasi* edu = mode==3 ? &panduan : nullptr;
        if (edu) cout << "Queue pesanan mengatur giliran. Queue BFS menampung lokasi yang akan diperiksa.\n";
        if (mode!=2) {
            antre.tambah({id++, "Axe", "Boots", 1});
            if (edu) edu->antrean(antre,"QUEUE | ENQUEUE #1","Pesanan pertama menjadi FRONT sekaligus REAR.");
            antre.tambah({id++, "Lina", "Staff", 3});
            if (edu) edu->antrean(antre,"QUEUE | ENQUEUE #2","Lina masuk di REAR. Axe tetap di FRONT.");
            target = 2;
            peta.jalur[0].buka = false;
            peta.jalur[1].buka = false;
            if (edu) {
                edu->graf(peta);
                cout << "Coba menu 5 saat Base terisolasi. Lalu buka jalur 2 lewat menu 4 dan ulangi menu 5.\n";
            } else cout << "Base terisolasi. Gunakan menu 4 untuk membuka jalur 2 ke Jungle.\n";
        }
        for (;;) {
            if (edu) edu->kembaliKeMenu();
            dasbor(peta,posisi,antre,target);
            cout << "\nCOURIER DELIVERY | Posisi: " << Peta::nama[posisi]
                 << "\n1. Tambah pesanan\n2. Lihat antrean\n3. Lihat peta\n"
                    "4. Buka/tutup jalur\n5. Proses pengiriman\n0. Keluar\n";
            switch (angka("Pilih: ",0,5)) {
            case 0: return 0;
            case 1: {
                string hero = teks("Nama hero: ");
                string item = teks("Nama item: ");
                for (int i = 0; i < Peta::lokasi; ++i)
                    cout << i+1 << ". " << Peta::nama[i] << '\n';
                int tujuan = angka("Lokasi hero: ",1,Peta::lokasi)-1;
                antre.tambah({id,hero,item,tujuan});
                cout << "Pesanan #" << id++ << " masuk antrean.\n";
                if (edu) edu->antrean(antre,"QUEUE | ENQUEUE","Pesanan baru masuk di REAR.");
                break;
            }
            case 2:
                if (edu) {
                    edu->antrean(antre,"QUEUE | FIFO","Baca dari FRONT ke REAR tanpa menghapus node.");
                    break;
                }
                if (!antre.pertama()) cout << "Antrean kosong.\n";
                antre.telusuri([](const Pesanan& x) {
                    cout << "#" << x.id << " | " << x.hero << " | " << x.item
                         << " | " << Peta::nama[x.tujuan] << '\n';
                });
                break;
            case 3: tampilPeta(peta); if (edu) edu->graf(peta); break;
            case 4: {
                tampilPeta(peta);
                auto& j = peta.jalur[angka("Balik status jalur nomor: ",1,Peta::jumlahJalur)-1];
                j.buka = !j.buka;
                cout << Peta::nama[j.a] << " <-> " << Peta::nama[j.b]
                     << (j.buka ? " dibuka.\n" : " ditutup.\n");
                if (edu) edu->graf(peta);
                break;
            }
            case 5: {
                const auto* pertama = antre.pertama();
                bool terakhir = target && pertama && pertama->id == target;
                prosesPengiriman(peta,antre,posisi,edu);
                const auto* berikut = antre.pertama();
                if (terakhir && (!berikut || berikut->id != target)) {
                    cout << "MISI SELESAI! Axe dan Lina sudah menerima item.\n";
                    target = 0;
                }
                break;
            }
            }
        }
    } catch (const AkhirInput&) {
        cout << "\nSimulasi selesai.\n";
    }
}
