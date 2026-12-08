// anggota.cpp - Modul Anggota (Mahasiswa B): F2 kelola anggota
#include <iostream>
#include <iomanip>
#include "sipus.h"

using namespace std;

void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    d.n = 0;
    d.kapasitas = kapasitasAwal;
    d.data = new Anggota[d.kapasitas];
}

void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Pola alokasi ulang array dinamis yang sama seperti modul buku untuk tipe struct Anggota
void perbesarAnggota(DaftarAnggota& d) {
    int kapasitasBaru = d.kapasitas * 2;
    Anggota* temp = new Anggota[kapasitasBaru];
    for (int i = 0; i < d.n; i++) {
        temp[i] = d.data[i];
    }
    delete[] d.data;
    d.data = temp;
    d.kapasitas = kapasitasBaru;
}

Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].id == id) {
            return &d.data[i];
        }
    }
    return nullptr;
}

bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    if (cariAnggota(d, a.id) != nullptr) {
        return false;
    }
    if (d.n == d.kapasitas) {
        perbesarAnggota(d);
    }
    d.data[d.n] = a;
    d.n++;
    return true;
}

bool ubahAnggota(DaftarAnggota& d, const string& id, const string& namaBaru, const string& prodiBaru) {
    Anggota* target = cariAnggota(d, id);
    if (target == nullptr) {
        return false;
    }
    target->nama = namaBaru;
    target->prodi = prodiBaru;
    return true;
}

void tampilkanDaftarAnggota(const DaftarAnggota& d) {
    if (d.n == 0) {
        cout << ">> Data anggota masih kosong.\n";
        return;
    }
    cout << "\nID        Nama                     Prodi               Pinjaman Aktif\n";
    for (int i = 0; i < d.n; i++) {
        cout << left << setw(10) << d.data[i].id
             << setw(25) << d.data[i].nama.substr(0, 23)
             << setw(20) << d.data[i].prodi.substr(0, 18)
             << d.data[i].sedangPinjam << "/" << MAKS_PINJAM << "\n";
    }
}