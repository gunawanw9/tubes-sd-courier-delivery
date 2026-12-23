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

## Mode 3 · Edukasi Queue & Graph
Pilih 3 pada layar awal. Tekan Enter untuk setiap langkah, a untuk menampilkan semua langkah tersisa hingga menu berikutnya, atau q untuk keluar saat jeda. Di menu biasa gunakan angka. Nomor langkah bertambah sepanjang sesi.

| Urutan demo | Yang bisa diamati |
| --- | --- |
| Mulai mode 3 | ENQUEUE Axe dan Lina. FRONT dan REAR ditunjukkan langsung pada node. Kedua jalur Base tertutup. |
| 5 | PEEK Axe. Rute ambil nol edge. Pencarian ke Mid gagal dan pesanan tetap di depan. |
| 4 lalu 2 | Jalur Base–Jungle dibuka dua arah. Menu 3 juga bisa dipakai untuk membaca adjacency list. |
| 5 | BFS dari Base memeriksa Jungle, lalu menemukan Top dan Mid. Ikuti parent dari Mid ke Jungle ke Base. Boots terkirim, DEQUEUE Axe. |
| 5 | Dari Mid kurir kembali ke Base lalu mengantar ke Top. Total empat edge. |
| 2 lalu 0 | Periksa kedua pointer kosong, lalu keluar. |

Menu 1 tetap bisa dipakai untuk menambah pesanan sendiri. Queue pesanan berisi node pesanan dan bertahan selama sesi. Queue BFS berisi indeks lokasi dan dimulai dari awal pada tiap ruas. Visited adalah himpunan lokasi dengan parent terisi, ditampilkan menurut indeks lokasi. Urutan Queue BFS dibaca dari kiri ke kanan. Rute terpendek dihitung dari parent, bukan dari seluruh isi antrean.

edukasi.hpp menayangkan data dari Antrean dan Peta::Jejak. Jejak mencatat keadaan awal dan hasil tiap ekspansi. BFS inti memakai waktu O(V+E) dan ruang bantu O(V). Penyalinan dan penayangan seluruh snapshot dapat menambah waktu dan ruang O(V²). Menampilkan Q pesanan membutuhkan O(Q).

## Pengujian ulang
Jalankan `bash tests/uji.sh` dari folder proyek dengan compiler C++17. Di macOS bisa memakai `CXX=clang++ bash tests/uji.sh`. Uji graf membandingkan BFS dengan Floyd-Warshall pada 32 konfigurasi jalan × 16 pasangan asal dan tujuan. Uji menu mencakup mode 1–3. Untuk mengulang transkrip otomatis setelah kompilasi, jalankan `./courier < tests/demo.txt`.

## Riwayat pengembangan

[COMMIT_LOG.txt](COMMIT_LOG.txt) memisahkan riwayat GitHub sebelum
Rev0.12 dari arsip catatan pengembangan terdahulu.

- [5b29ea2](https://github.com/gunawanw9/tubes-sd-courier-delivery/commit/5b29ea21c9a1fa087fd03214f3b6874c340f4959) memuat simulasi console, antrean FIFO dan pencarian rute BFS.
- [d8e7517](https://github.com/gunawanw9/tubes-sd-courier-delivery/commit/d8e7517595fa53b252ed293d3154bdcc9946bcdd) menambahkan Mode Edukasi dan pengujian 512 kasus graf.
- Rev0.12 memperbarui dokumentasi. Lihat [riwayat main](https://github.com/gunawanw9/tubes-sd-courier-delivery/commits/main/) untuk daftar commit terbaru.

## Struktur data dan operasi

| Struktur data | Implementasi | Operasi |
|---|---|---|
| Queue pesanan | Singly linked list dengan FRONT dan REAR | ENQUEUE, PEEK dan DEQUEUE O(1), traversal O(Q) |
| Graph | Adjacency list dua arah | BFS O(V + E) |
| Queue BFS | Array indeks lokasi | Memeriksa lokasi secara FIFO |
| Parent | Array integer | Menandai kunjungan dan merekonstruksi rute dalam O(V) |

Q adalah jumlah pesanan, V jumlah lokasi dan E jumlah jalur.
Kurir hanya mengeluarkan pesanan setelah rute pengambilan dan
pengantaran tersedia. Pengujian mencakup kegagalan pada kedua
ruas, antrean kosong dan penambahan pesanan setelah antrean kosong.

Simulasi menggunakan satu kurir, empat lokasi dan lima jalur dengan
biaya yang sama. Posisi hero tetap selama pengiriman.
