#include "graph.h"
#include <iostream>
using namespace std;

bool addVertex(Graph& g, int id, const string& nama) {
    if (g.jumlahLokasi == MAX_LOKASI || findVertex(g, id) != -1 || nama.empty()) return false;
    g.lokasi[g.jumlahLokasi++] = {id, nama};
    return true;
}

int findVertex(const Graph& g, int id) {
    for (int i = 0; i < g.jumlahLokasi; i++)
        if (g.lokasi[i].id == id) return i;
    return -1;
}

bool addEdge(Graph& g, int asal, int tujuan) {
    int a = findVertex(g, asal), b = findVertex(g, tujuan);
    if (a < 0 || b < 0 || a == b || g.jalur[a][b]) return false;
    g.jalur[a][b] = g.jalur[b][a] = true;
    return true;
}

bool removeEdge(Graph& g, int asal, int tujuan) {
    int a = findVertex(g, asal), b = findVertex(g, tujuan);
    if (a < 0 || b < 0 || a == b || !g.jalur[a][b]) return false;
    g.jalur[a][b] = g.jalur[b][a] = false;
    return true;
}

void createGraph(Graph& g) {
    g = Graph{};
    addVertex(g, 1, "Pendaftaran");
    addVertex(g, 2, "Ruang Dokter Umum");
    addVertex(g, 3, "Ruang Diagnosis");
    addVertex(g, 4, "Apotek");
    addVertex(g, 5, "Ruang Perawatan");
    addEdge(g, 1, 2);
    addEdge(g, 1, 3);
    addEdge(g, 1, 4);
    addEdge(g, 2, 5);
    addEdge(g, 5, 3);
}

void displayGraph(const Graph& g) {
    cout << "\n=== Peta Rumah Sakit dan Jalur ===\n";
    for (int i = 0; i < g.jumlahLokasi; i++) {
        cout << g.lokasi[i].id << ". " << g.lokasi[i].nama << " -> ";
        bool ada = false;
        for (int j = 0; j < g.jumlahLokasi; j++) {
            if (!g.jalur[i][j]) continue;
            if (ada) cout << ", ";
            cout << g.lokasi[j].nama;
            ada = true;
        }
        if (!ada) cout << "(tidak ada jalur)";
        cout << '\n';
    }
}

int cariRute(const Graph& g, int asal, int tujuan, int rute[MAX_LOKASI]) {
    int antrean[MAX_LOKASI], depan = 0, belakang = 0;
    int sebelumnya[MAX_LOKASI];
    bool dikunjungi[MAX_LOKASI]{};
    antrean[belakang++] = asal;
    dikunjungi[asal] = true;
    sebelumnya[asal] = -1;
    while (depan < belakang && !dikunjungi[tujuan]) {
        int u = antrean[depan++];
        for (int v = 0; v < g.jumlahLokasi; v++) {
            if (g.jalur[u][v] && !dikunjungi[v]) {
                dikunjungi[v] = true;
                sebelumnya[v] = u;
                antrean[belakang++] = v;
            }
        }
    }
    if (!dikunjungi[tujuan]) return 0;
    // Hitung panjang dahulu, lalu isi dari belakang agar urutannya asal -> tujuan.
    int panjang = 0;
    for (int v = tujuan; v != -1; v = sebelumnya[v]) panjang++;
    int posisi = panjang - 1;
    for (int v = tujuan; v != -1; v = sebelumnya[v]) rute[posisi--] = v;
    return panjang;
}

void displayRute(const Graph& g, const int rute[], int panjang) {
    for (int i = 0; i < panjang; i++) {
        if (i) cout << " -> ";
        cout << g.lokasi[rute[i]].nama;
    }
    cout << '\n';
}
