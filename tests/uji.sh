#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for src in tests/antrean tests/graf main; do
    "${CXX:-c++}" -std=c++17 -Wall -Wextra -pedantic "$src.cpp" -o "$tmp/program"
    if [ "$src" != main ]; then "$tmp/program"; fi
done
echo 'PASS | FIFO, FRONT dan REAR'
uji() { printf '%b' "$1" | "$tmp/program" > "$tmp/log"; }
ada() { grep -Fq "$1" "$tmp/log" || { cat "$tmp/log"; echo "Tidak ditemukan: $1"; exit 1; }; }
uji '1\n5\n4\n2\n5\n5\n0\n'
ada 'Tertunda #1'
ada 'MISI SELESAI'
uji '2\n1\nSven\nWard\n4\n5\n2\n0\n'
ada 'Terkirim #1: Ward untuk Sven di Top'
ada 'Antrean kosong.'
echo 'PASS | Mode 1 dan 2'
uji '3\n\n\n\n5\na\n4\n2\na\n5\na\n5\na\n5\na\n1\nSven\nWard\n4\na\n2\na\n0\n'
ada 'QUEUE | TERTUNDA'
ada 'Queue BFS = [Top, Mid]'
ada 'parent[Mid] = Jungle'
ada 'Rute terpendek: Base -> Jungle -> Mid | 2 edge'
ada 'Lina | Staff | Top  FRONT  REAR'
ada 'Total perjalanan = 4 edge'
ada 'MISI SELESAI'
ada 'Tidak ada pesanan. BFS tidak dijalankan.'
ada 'Sven | Ward | Top  FRONT  REAR'
test "$(grep -c 'QUEUE | DEQUEUE' "$tmp/log")" = 2
uji '3\na\n4\n2\na\n5\na\n4\n2\na\n5\na\n2\na\n0\n'
ada 'Tertunda #2. Jalur terputus: Mid -> Base'
ada 'Pencarian rute antar dilewati.'
ada 'Posisi: Mid'
test "$(grep -c 'QUEUE | DEQUEUE' "$tmp/log")" = 1
uji '3\nq\n'
ada 'Simulasi selesai.'
echo 'PASS | Mode 3, dua jenis kegagalan, misi, antrean kosong, tambah ulang dan keluar'
