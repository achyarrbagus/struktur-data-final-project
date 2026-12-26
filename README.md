# Patient Queue Simulator

Simulasi console antrean pasien yang terinspirasi mekanik Patient Queue di Two Point Hospital, untuk tugas Struktur Data.

**Achyar Bagus Pambudi — 103042500020**  
**Annasya Zakira — 103042500072**

Setiap ruang layanan memiliki queue berbasis linked node. Pasien yang lebih dahulu masuk ke antrean suatu ruang akan diperiksa lebih dahulu (FIFO). Antrean tiap ruang berjalan secara terpisah, ID pasien harus unik selama masih menunggu di seluruh ruang. Setelah diperiksa, pasien dapat pulang atau dirujuk ke antrean ruang lain, dan pemeriksaannya dicatat dalam riwayat berbasis singly linked list.

Peta rumah sakit menggunakan graph tak berarah berbentuk adjacency matrix: simpul adalah lokasi dan sisi adalah jalur antarlokasi. Pendaftaran merupakan titik masuk, sedangkan ruang lain dapat dipilih sebagai ruang layanan. Rute pasien dicari dengan BFS, jika tidak ada rute, pendaftaran atau rujukan ditolak. Data hanya tersimpan selama program berjalan.

## Menjalankan

Memerlukan compiler C++17 dan `make`.

```sh
make
./patient_queue
```

Tanpa make: `g++ -std=c++17 -Wall -Wextra -pedantic main.cpp rumahsakit.cpp queue.cpp graph.cpp riwayat.cpp -o patient_queue`.

Menu menyediakan peta, pendaftaran pasien ke ruang, tampilan antrean, pemeriksaan dan rujukan pasien terdepan, riwayat pemeriksaan, serta buka dan tutup jalur. Pilih 0 atau akhiri input untuk keluar.

`queue.h/cpp` mengimplementasikan antrean, `graph.h/cpp` menyimpan peta dan mencari rute, `riwayat.h/cpp` menyimpan riwayat, `rumahsakit.h/cpp` menangani proses pendaftaran dan pemeriksaan, `main.cpp` menangani menu. Ini adalah penyederhanaan mekanik, bukan simulasi lengkap permainan.
