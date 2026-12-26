#include "rumahsakit.h"

void createRumahSakit(RumahSakit& rs) { createGraph(rs.peta); }

void clearRumahSakit(RumahSakit& rs) {
    for (int i = 0; i < rs.peta.jumlahLokasi; i++) clearQueue(rs.antrean[i]);
    clearRiwayat(rs.riwayat);
}

int cariRuangPasien(const RumahSakit& rs, int idPasien) {
    for (int i = 0; i < rs.peta.jumlahLokasi; i++)
        if (idDalamQueue(rs.antrean[i], idPasien)) return i;
    return -1;
}

Hasil daftarkanPasien(RumahSakit& rs, const Pasien& pasien, int ruang, int rute[], int& panjang) {
    panjang = cariRute(rs.peta, PENDAFTARAN, ruang, rute);
    if (panjang == 0) return TIDAK_ADA_RUTE;
    enqueue(rs.antrean[ruang], pasien);
    return BERHASIL;
}

Hasil periksaPasienTerdepan(RumahSakit& rs, int ruang, int tujuan, int rute[], int& panjang) {
    panjang = 0;
    if (!rs.antrean[ruang].front) return ANTREAN_KOSONG;
    if (tujuan != PULANG) {
        panjang = cariRute(rs.peta, ruang, tujuan, rute);
        if (panjang == 0) return TIDAK_ADA_RUTE;
    }
    Pasien pasien;
    dequeue(rs.antrean[ruang], pasien);
    insertLast(rs.riwayat, {pasien, ruang, tujuan});
    if (tujuan != PULANG) enqueue(rs.antrean[tujuan], pasien);
    return BERHASIL;
}
