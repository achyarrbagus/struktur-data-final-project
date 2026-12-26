#include "riwayat.h"
#include <iostream>
using namespace std;

void insertLast(ListRiwayat& l, const Pemeriksaan& p) {
    NodeRiwayat* node = new NodeRiwayat{p, nullptr};
    if (l.last) l.last->next = node;
    else l.first = node;
    l.last = node;
}

const NodeRiwayat* cariRiwayat(const ListRiwayat& l, int idPasien) {
    for (const NodeRiwayat* node = l.first; node; node = node->next)
        if (node->data.pasien.id == idPasien) return node;
    return nullptr;
}

void displayRiwayat(const ListRiwayat& l, const Graph& g) {
    cout << "\n=== Riwayat Pemeriksaan ===\n";
    if (!l.first) { cout << "Belum ada pemeriksaan.\n"; return; }
    int urutan = 1;
    for (const NodeRiwayat* node = l.first; node; node = node->next) {
        const Pemeriksaan& p = node->data;
        cout << urutan++ << ". ID: " << p.pasien.id << " | Nama: " << p.pasien.nama
             << " | Ruang: " << g.lokasi[p.ruang].nama << " | Tindak lanjut: "
             << (p.tujuan == PULANG ? "Pulang" : g.lokasi[p.tujuan].nama) << '\n';
    }
}

void clearRiwayat(ListRiwayat& l) {
    while (l.first) {
        NodeRiwayat* node = l.first;
        l.first = node->next;
        delete node;
    }
    l.last = nullptr;
}
