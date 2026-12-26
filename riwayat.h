#ifndef RIWAYAT_H
#define RIWAYAT_H
#include "queue.h"
#include "graph.h"
// Singly linked list riwayat, urut dari pemeriksaan paling awal.
// tujuan = indeks ruang rujukan, atau PULANG jika pasien selesai.
const int PULANG = -1;
struct Pemeriksaan { Pasien pasien; int ruang; int tujuan; };
struct NodeRiwayat { Pemeriksaan data; NodeRiwayat* next; };
struct ListRiwayat { NodeRiwayat* first = nullptr; NodeRiwayat* last = nullptr; };
void insertLast(ListRiwayat& l, const Pemeriksaan& p);
const NodeRiwayat* cariRiwayat(const ListRiwayat& l, int idPasien);
void displayRiwayat(const ListRiwayat& l, const Graph& g);
void clearRiwayat(ListRiwayat& l);
#endif
