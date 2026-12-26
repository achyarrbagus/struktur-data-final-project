#include "graph.h"
#include <iostream>
using namespace std;
bool addVertex(Graph& g, int id, const string& nama) {
    if (g.jumlahLokasi == MAX_LOKASI || findVertex(g,id) != -1 || nama.empty()) return false;
    g.lokasi[g.jumlahLokasi++] = {id,nama}; return true;
}
int findVertex(const Graph& g, int id) { for(int i=0;i<g.jumlahLokasi;i++) if(g.lokasi[i].id==id) return i; return -1; }
bool addEdge(Graph& g,int asal,int tujuan) { int a=findVertex(g,asal), b=findVertex(g,tujuan); if(a<0||b<0||a==b||g.jalur[a][b]) return false; g.jalur[a][b]=g.jalur[b][a]=true; return true; }
bool removeEdge(Graph& g,int asal,int tujuan) { int a=findVertex(g,asal), b=findVertex(g,tujuan); if(a<0||b<0||a==b||!g.jalur[a][b]) return false; g.jalur[a][b]=g.jalur[b][a]=false; return true; }
void createGraph(Graph& g) { g=Graph{}; addVertex(g,1,"Pendaftaran"); addVertex(g,2,"Ruang Dokter Umum"); addVertex(g,3,"Ruang Diagnosis"); addVertex(g,4,"Apotek"); addVertex(g,5,"Ruang Perawatan"); addEdge(g,1,2); addEdge(g,1,3); addEdge(g,1,4); addEdge(g,2,5); addEdge(g,5,3); }
void displayGraph(const Graph& g) { cout << "\n=== Peta Rumah Sakit dan Jalur ===\n"; for(int i=0;i<g.jumlahLokasi;i++){ cout<<g.lokasi[i].id<<". "<<g.lokasi[i].nama<<" -> "; bool ada=false; for(int j=0;j<g.jumlahLokasi;j++) if(g.jalur[i][j]) { if(ada) cout<<", "; cout<<g.lokasi[j].nama; ada=true; } if(!ada) cout<<"(tidak ada jalur)"; cout<<'\n'; } }
