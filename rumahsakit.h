#ifndef RUMAHSAKIT_H
#define RUMAHSAKIT_H
#include "graph.h"
#include "queue.h"
#include "riwayat.h"
// antrean[i] adalah antrean milik ruang peta.lokasi[i].
const int PENDAFTARAN = 0;
struct RumahSakit { Graph peta; QueuePasien antrean[MAX_LOKASI]; ListRiwayat riwayat; };
enum Hasil { BERHASIL, ANTREAN_KOSONG, TIDAK_ADA_RUTE };
void createRumahSakit(RumahSakit& rs);
void clearRumahSakit(RumahSakit& rs);
// Indeks ruang tempat pasien menunggu, atau -1.
int cariRuangPasien(const RumahSakit& rs, int idPasien);
// Mengantar pasien dari Pendaftaran ke ruang, lalu memasukkannya ke antrean.
Hasil daftarkanPasien(RumahSakit& rs, const Pasien& pasien, int ruang, int rute[], int& panjang);
// Memeriksa pasien terdepan, mencatat riwayat, lalu merujuknya ke tujuan atau PULANG.
// Jika rute rujukan tidak ada, pasien tetap di depan antrean.
Hasil periksaPasienTerdepan(RumahSakit& rs, int ruang, int tujuan, int rute[], int& panjang);
#endif
