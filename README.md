# Patient Queue Simulator

Simulasi console antrean pasien yang terinspirasi mekanik Patient Queue di Two Point Hospital, untuk tugas Struktur Data.

**Achyar Bagus Pambudi — 103042500020**  
**Annasya Zakira — 103042500072**

Setiap ruang layanan memiliki queue berbasis linked node. Pasien yang lebih dahulu masuk ke antrean suatu ruang akan diperiksa lebih dahulu (FIFO). Antrean tiap ruang berjalan secara terpisah; ID pasien harus unik selama masih menunggu di seluruh ruang. Setelah diperiksa, pasien keluar dari antrean dan dicatat dalam riwayat sesi.

Peta rumah sakit menggunakan graph tak berarah berbentuk adjacency matrix: simpul adalah lokasi dan sisi adalah jalur antarlokasi. Pendaftaran merupakan titik masuk, sedangkan ruang lain dapat dipilih sebagai ruang layanan. Graph menampilkan hubungan antarruang; peta tidak menentukan urutan pemeriksaan. Data hanya tersimpan selama program berjalan.

## Menjalankan

Memerlukan compiler C++17 dan `make`; pengujian memerlukan Python 3.

```sh
make
./patient_queue
make test
```

Tanpa make: `g++ -std=c++17 -Wall -Wextra -pedantic main.cpp queue.cpp graph.cpp -o patient_queue`.

Menu menyediakan peta, pendaftaran pasien ke ruang, tampilan antrean, pemeriksaan pasien terdepan, dan riwayat pemeriksaan. Pilih 0 atau akhiri input untuk keluar.

`queue.h/cpp` mengimplementasikan antrean, `graph.h/cpp` menyimpan peta, `main.cpp` menangani menu, dan `tests/test_cli.py` menguji alur console. Ini adalah penyederhanaan mekanik, bukan simulasi lengkap permainan.
