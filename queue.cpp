#include "queue.h"
#include <iostream>
void enqueue(QueuePasien& q, const Pasien& pasien) {
    NodePasien* node = new NodePasien{pasien, nullptr};
    if (q.rear) q.rear->next = node;
    else q.front = node;
    q.rear = node;
}
bool dequeue(QueuePasien& q, Pasien& pasien) {
    if (!q.front) return false;
    NodePasien* node = q.front;
    pasien = node->data;
    q.front = node->next;
    if (!q.front) q.rear = nullptr;
    delete node;
    return true;
}
bool idDalamQueue(const QueuePasien& q, int id) {
    for (NodePasien* node = q.front; node; node = node->next)
        if (node->data.id == id) return true;
    return false;
}
void displayQueue(const QueuePasien& q) {
    if (!q.front) { std::cout << "Antrean kosong.\n"; return; }
    int urutan = 1;
    for (NodePasien* node = q.front; node; node = node->next)
        std::cout << urutan++ << ". ID: " << node->data.id << " | Nama: " << node->data.nama << '\n';
}
void clearQueue(QueuePasien& q) { Pasien pasien; while (dequeue(q, pasien)) {} }
