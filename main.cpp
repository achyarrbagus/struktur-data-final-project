#include "rumahsakit.h"
#include <iostream>
#include <sstream>
using namespace std;

// Fungsi input mengembalikan false jika input berakhir (EOF).
static bool baca(const string& prompt, string& s) {
    cout << prompt;
    if (getline(cin, s)) return true;
    cout << "\nInput berakhir.\n";
    return false;
}
static bool angka(const string& prompt, int& n) {
    string s;
    while (baca(prompt, s)) {
        stringstream ss(s); char c;
        if (ss >> n && !(ss >> c)) return true;
        cout << "Masukkan bilangan bulat yang valid.\n";
    }
    return false;
}
static bool teks(const string& prompt, string& s) {
    while (baca(prompt, s)) {
        if (s.find_first_not_of(" \t\r\n") != string::npos) return true;
        cout << "Input tidak boleh kosong.\n";
    }
    return false;
}
static bool pilihRuang(const Graph& g, int& ruang) {
    int id;
    while (angka("ID ruang layanan: ", id)) {
        ruang = findVertex(g, id);
        if (ruang > PENDAFTARAN) return true;
        cout << "Ruang layanan tidak tersedia. Pilih ruang selain Pendaftaran.\n";
    }
    return false;
}

static bool menuTambahPasien(RumahSakit& rs) {
    displayGraph(rs.peta);
    int ruang, rute[MAX_LOKASI], panjang;
    if (!pilihRuang(rs.peta, ruang)) return false;
    Pasien pasien;
    while (true) {
        if (!angka("ID pasien: ", pasien.id)) return false;
        int posisi = cariRuangPasien(rs, pasien.id);
        if (posisi < 0) break;
        cout << "ID sudah digunakan dalam antrean " << rs.peta.lokasi[posisi].nama << ".\n";
    }
    const NodeRiwayat* lama = cariRiwayat(rs.riwayat, pasien.id);
    if (lama) {
        pasien.nama = lama->data.pasien.nama;
        cout << "Pasien lama: " << pasien.nama << ".\n";
    } else if (!teks("Nama pasien: ", pasien.nama)) return false;

    if (daftarkanPasien(rs, pasien, ruang, rute, panjang) == TIDAK_ADA_RUTE) {
        cout << "Tidak ada rute dari Pendaftaran ke " << rs.peta.lokasi[ruang].nama
             << ". Pasien tidak didaftarkan.\n";
        return true;
    }
    cout << "Rute pasien: ";
    displayRute(rs.peta, rute, panjang);
    cout << "Pasien ditambahkan ke antrean " << rs.peta.lokasi[ruang].nama << ".\n";
    return true;
}

static bool menuLihatAntrean(const RumahSakit& rs) {
    displayGraph(rs.peta);
    int ruang;
    if (!pilihRuang(rs.peta, ruang)) return false;
    cout << "\n=== Antrean " << rs.peta.lokasi[ruang].nama << " ===\n";
    displayQueue(rs.antrean[ruang]);
    return true;
}

static bool menuPeriksaPasien(RumahSakit& rs) {
    displayGraph(rs.peta);
    int ruang, rute[MAX_LOKASI], panjang;
    if (!pilihRuang(rs.peta, ruang)) return false;
    if (!rs.antrean[ruang].front) { cout << "Antrean kosong.\n"; return true; }
    Pasien pasien = rs.antrean[ruang].front->data;
    cout << "Pasien terdepan: " << pasien.nama << " (ID: " << pasien.id << ")\n";
    int id, tujuan;
    while (true) {
        if (!angka("ID ruang rujukan (0 = pulang): ", id)) return false;
        tujuan = (id == 0) ? PULANG : findVertex(rs.peta, id);
        if (id == 0 || (tujuan > PENDAFTARAN && tujuan != ruang)) break;
        cout << "Ruang rujukan tidak valid. Pilih ruang layanan lain.\n";
    }
    if (periksaPasienTerdepan(rs, ruang, tujuan, rute, panjang) == TIDAK_ADA_RUTE) {
        cout << "Tidak ada rute ke ruang rujukan. Pasien tetap di depan antrean.\n";
        return true;
    }
    cout << "Pasien diperiksa: " << pasien.nama << " (ID: " << pasien.id << ") di "
         << rs.peta.lokasi[ruang].nama << ".\n";
    if (tujuan == PULANG) { cout << "Pasien selesai dan pulang.\n"; return true; }
    cout << "Rute pasien: ";
    displayRute(rs.peta, rute, panjang);
    cout << "Pasien masuk antrean " << rs.peta.lokasi[tujuan].nama << ".\n";
    return true;
}

static bool menuUbahJalur(Graph& g, bool buka) {
    displayGraph(g);
    int a, b;
    if (!angka("ID lokasi asal: ", a) || !angka("ID lokasi tujuan: ", b)) return false;
    if (findVertex(g, a) < 0 || findVertex(g, b) < 0) cout << "Lokasi tidak tersedia.\n";
    else if (a == b) cout << "Lokasi asal dan tujuan tidak boleh sama.\n";
    else if (buka) cout << (addEdge(g, a, b) ? "Jalur berhasil dibuka.\n" : "Jalur sudah ada.\n");
    else cout << (removeEdge(g, a, b) ? "Jalur berhasil ditutup.\n" : "Jalur belum ada.\n");
    return true;
}

int main() {
    RumahSakit rs;
    createRumahSakit(rs);
    bool berjalan = true;
    while (berjalan) {
        cout << "\n=== PATIENT QUEUE SIMULATOR ===\n"
             << "1. Lihat peta rumah sakit\n2. Tambah pasien ke antrean\n"
             << "3. Lihat antrean ruang\n4. Periksa pasien terdepan\n"
             << "5. Lihat riwayat pemeriksaan\n6. Buka jalur\n7. Tutup jalur\n0. Keluar\n";
        int pilihan;
        if (!angka("Pilihan: ", pilihan)) break;
        switch (pilihan) {
            case 0: berjalan = false; break;
            case 1: displayGraph(rs.peta); break;
            case 2: berjalan = menuTambahPasien(rs); break;
            case 3: berjalan = menuLihatAntrean(rs); break;
            case 4: berjalan = menuPeriksaPasien(rs); break;
            case 5: displayRiwayat(rs.riwayat, rs.peta); break;
            case 6: berjalan = menuUbahJalur(rs.peta, true); break;
            case 7: berjalan = menuUbahJalur(rs.peta, false); break;
            default: cout << "Pilihan tidak tersedia.\n";
        }
    }
    clearRumahSakit(rs);
    cout << "Program selesai.\n";
}

