# Patient Queue Simulator

Simulasi console antrean pasien yang terinspirasi mekanik Patient Queue di Two Point Hospital, untuk tugas Struktur Data.

**Achyar Bagus Pambudi — 103042500020**  
**Annasya Zakira — 103042500072**

## Fitur

1. Melihat peta rumah sakit dan jalur antarlokasi.
2. Mendaftarkan pasien ke ruang layanan; program menampilkan rutenya dari Pendaftaran.
3. Melihat antrean suatu ruang.
4. Memeriksa pasien terdepan, lalu memulangkan atau merujuknya ke ruang lain. Pasien yang dirujuk masuk ke belakang antrean ruang tujuan.
5. Melihat riwayat pemeriksaan selama sesi berjalan.
6. Membuka atau menutup jalur; perubahan ini memengaruhi rute pasien.

ID pasien harus unik selama masih menunggu di seluruh ruang. Pasien yang sudah pernah diperiksa dapat mendaftar lagi dengan ID yang sama dan namanya diambil dari riwayat. Data hanya tersimpan selama program berjalan.

## Struktur data

| Struktur data | Jenis | Peran |
|---|---|---|
| Queue (linked node) | Linier | Satu antrean FIFO untuk setiap ruang |
| Singly linked list | Linier | Riwayat pemeriksaan, disisipkan di akhir |
| Graph tak berarah (adjacency matrix) | Nonlinier | Peta rumah sakit; BFS mencari rute dengan jalur paling sedikit |

Jika tidak ada rute, pendaftaran ditolak dan rujukan dibatalkan (pasien tetap di depan antrean).

## Menjalankan

Memerlukan compiler C++17 dan `make`.

```sh
make
./patient_queue
```

Tanpa make: `g++ -std=c++17 -Wall -Wextra -pedantic main.cpp rumahsakit.cpp queue.cpp graph.cpp riwayat.cpp -o patient_queue`.

Pilih 0 atau akhiri input untuk keluar.

## Berkas

- `queue.h/cpp`: ADT antrean pasien.
- `riwayat.h/cpp`: ADT singly linked list riwayat.
- `graph.h/cpp`: ADT graph dan pencarian rute BFS.
- `rumahsakit.h/cpp`: proses utama mekanik (pendaftaran, pemeriksaan, rujukan).
- `main.cpp`: menu dan validasi input.

Ini adalah penyederhanaan mekanik, bukan simulasi lengkap permainan.
