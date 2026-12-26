#ifndef QUEUE_H
#define QUEUE_H
#include <string>
struct Pasien { int id; std::string nama; };
struct NodePasien { Pasien data; NodePasien* next; };
struct QueuePasien { NodePasien* front = nullptr; NodePasien* rear = nullptr; };
void enqueue(QueuePasien& q, const Pasien& pasien);
bool dequeue(QueuePasien& q, Pasien& pasien);
bool idDalamQueue(const QueuePasien& q, int id);
void displayQueue(const QueuePasien& q);
void clearQueue(QueuePasien& q);
#endif
