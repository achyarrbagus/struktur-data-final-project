#include "queue.h"
#include "graph.h"
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

static string baca(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) { cout << "\nInput berakhir.\n"; return ""; }
    return s;
}
static bool angka(const string& prompt, int& n) {
    while (true) {
        string s = baca(prompt);
        if (!cin) return false;
        stringstream ss(s); char c;
        if (ss >> n && !(ss >> c)) return true;
        cout << "Masukkan bilangan bulat yang valid.\n";
    }
}
static bool teks(const string& prompt, string& s) {
    while (true) {
        s = baca(prompt);
        if (!cin) return false;
        if (s.find_first_not_of(" \t\r\n") != string::npos) return true;
        cout << "Input tidak boleh kosong.\n";
    }
}
struct Pemeriksaan { Pasien pasien; int ruang; };
int main() {
    Graph g; createGraph(g);
    QueuePasien antrean[MAX_LOKASI];
    vector<Pemeriksaan> riwayat;
    bool berjalan = true;
    while (berjalan) {
        cout << "\n=== PATIENT QUEUE SIMULATOR ===\n"
             << "1. Lihat peta rumah sakit\n2. Tambah pasien ke antrean\n"
             << "3. Lihat antrean ruang\n4. Periksa pasien terdepan\n"
             << "5. Lihat riwayat pemeriksaan\n0. Keluar\n";
        int pilihan;
        if (!angka("Pilihan: ", pilihan) || pilihan == 0) break;
        if (pilihan == 1) { displayGraph(g); continue; }
        if (pilihan == 5) {
            cout << "\n=== Riwayat Pemeriksaan ===\n";
            if (riwayat.empty()) cout << "Belum ada pemeriksaan.\n";
            for (const auto& r : riwayat)
                cout << "ID: " << r.pasien.id << " | Nama: " << r.pasien.nama
                     << " | Ruang: " << g.lokasi[r.ruang].nama << '\n';
            continue;
        }
        if (pilihan < 2 || pilihan > 4) { cout << "Pilihan tidak tersedia.\n"; continue; }
        displayGraph(g);
        int idRuang, ruang;
        do {
            if (!angka("ID ruang layanan: ", idRuang)) { berjalan = false; break; }
            ruang = findVertex(g, idRuang);
            if (ruang <= 0) cout << "Ruang layanan tidak tersedia. Pilih ruang selain Pendaftaran.\n";
        } while (ruang <= 0);
        if (!berjalan) break;
        if (pilihan == 2) {
            Pasien pasien;
            bool duplikat;
            do {
                if (!angka("ID pasien: ", pasien.id)) { berjalan = false; break; }
                duplikat = false;
                for (int i = 1; i < g.jumlahLokasi; ++i)
                    if (idDalamQueue(antrean[i], pasien.id)) duplikat = true;
                if (duplikat) cout << "ID sudah digunakan dalam antrean.\n";
            } while (duplikat);
            if (!berjalan || !teks("Nama pasien: ", pasien.nama)) break;
            enqueue(antrean[ruang], pasien);
            cout << "Pasien ditambahkan ke antrean " << g.lokasi[ruang].nama << ".\n";
        } else if (pilihan == 3) {
            cout << "\n=== Antrean " << g.lokasi[ruang].nama << " ===\n";
            displayQueue(antrean[ruang]);
        } else {
            Pasien pasien;
            if (dequeue(antrean[ruang], pasien)) {
                riwayat.push_back({pasien, ruang});
                cout << "Pasien diperiksa: " << pasien.nama << " (ID: " << pasien.id
                     << ") di " << g.lokasi[ruang].nama << ".\n";
            } else cout << "Antrean kosong.\n";
        }
    }
    for (int i = 0; i < g.jumlahLokasi; ++i) clearQueue(antrean[i]);
    cout << "Program selesai.\n";
}
