# Courier Delivery Arena — edisi terminal
Gunawan Wibisono · 103042500037 · IF-49-PJJ-01

Simulasi mekanik pengantaran item Dota 2 untuk Tugas Besar Struktur Data. Satu kurir mengambil barang di Base dan melayani hero sesuai urutan masuk pesanan.

## Menjalankan di macOS M2
Buka Terminal di folder proyek. Dengan compiler C++17 dari Apple Command Line Tools, jalankan `bash console.command`. Skrip mengompilasi main.cpp lalu menjalankan program. Pada Linux, gunakan `g++ -std=c++17 main.cpp -o courier` lalu `./courier`.

## Demo misi
1. Pilih mode 1 lalu menu 2. Axe berada di depan Lina.
2. Pilih 5 lalu 2. Kedua akses Base tertutup dan pesanan Axe tetap di depan.
3. Pilih 4, masukkan nomor jalur 2, lalu pilih 5. Boots sampai di Mid lewat Jungle.
4. Pilih 2 untuk melihat pesanan Lina, lalu 5 untuk mengantarnya. Kurir kembali ke Base sebelum menuju Top.
5. Pilih 2 untuk melihat antrean kosong dan 0 untuk keluar.

Mode 2 menyediakan simulasi bebas. Menu 1 menambah pesanan, menu 3 menampilkan jalan dan statusnya. Pada peta, ● menandai posisi kurir, [n] menandai jalan terbuka dan ×n× menandai jalan tertutup.

## Implementasi dan pengujian
antrean.hpp mengimplementasikan FIFO dengan singly linked list. peta.hpp menyimpan adjacency list dua arah dan menjalankan BFS. pengiriman.hpp memeriksa kedua ruas perjalanan sebelum mengeluarkan pesanan. main.cpp menyediakan menu terminal. Riwayat commit terkait sumber disimpan di COMMIT_LOG.txt. Untuk menguji antrean, jalankan `clang++ -std=c++17 tests/antrean.cpp -o /tmp/uji-antrean && /tmp/uji-antrean`. Uji selesai tanpa keluaran ketika semua assertion terpenuhi.
