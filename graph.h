#ifndef GRAPH_H
#define GRAPH_H
#include <string>
const int MAX_LOKASI = 20;
struct Lokasi { int id; std::string nama; };
struct Graph { Lokasi lokasi[MAX_LOKASI]; bool jalur[MAX_LOKASI][MAX_LOKASI]{}; int jumlahLokasi = 0; };
void createGraph(Graph& g);
bool addVertex(Graph& g, int id, const std::string& nama);
int findVertex(const Graph& g, int id);
bool addEdge(Graph& g, int asal, int tujuan);
bool removeEdge(Graph& g, int asal, int tujuan);
void displayGraph(const Graph& g);
// BFS. asal dan tujuan berupa INDEKS lokasi. Mengisi rute[] dengan indeks
// lokasi yang dilewati dan mengembalikan jumlahnya (0 = tidak ada rute).
int cariRute(const Graph& g, int asal, int tujuan, int rute[MAX_LOKASI]);
void displayRute(const Graph& g, const int rute[], int panjang);
#endif
