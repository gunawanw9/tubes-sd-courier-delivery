#pragma once
#include <string>

struct Pesanan {
    int id;
    std::string hero, item;
    int tujuan;
};

class Antrean {
    struct Node {
        Pesanan data;
        Node* next;
    };
    Node* depan = nullptr;
    Node* belakang = nullptr;

public:
    Antrean() = default;
    Antrean(const Antrean&) = delete;
    Antrean& operator=(const Antrean&) = delete;
    ~Antrean() {
        while (depan) keluarkan();
    }

    void tambah(const Pesanan& p) {
        Node* baru = new Node{p, nullptr};
        if (belakang) belakang->next = baru;
        else depan = baru;
        belakang = baru;
    }
    const Pesanan* pertama() const {
        return depan ? &depan->data : nullptr;
    }
    const Pesanan* terakhir() const {
        return belakang ? &belakang->data : nullptr;
    }
    void keluarkan() {
        if (!depan) return;
        Node* lama = depan;
        depan = depan->next;
        delete lama;
        if (!depan) belakang = nullptr;
    }
    template<class Aksi>
    void telusuri(Aksi aksi) const {
        for (const Node* n = depan; n; n = n->next) aksi(n->data);
    }
};
