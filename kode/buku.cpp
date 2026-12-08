// buku.cpp - Modul Buku (Mahasiswa A): F1 kelola buku
#include <iostream>
#include <iomanip>
#include <cctype>
#include "sipus.h"

using namespace std;

// Mengalokasikan array dinamis awal di memori heap menggunakan operator new[]
void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    d.n = 0;
    d.kapasitas = kapasitasAwal;
    d.data = new Buku[d.kapasitas];
}

// Menghapus array di heap saat program selesai agar tidak terjadi memory leak
void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Memperbesar kapasitas array 2x lipat saat penuh dengan cara salin ke array baru lalu hapus array lama
void perbesarBuku(DaftarBuku& d) {
    int kapasitasBaru = d.kapasitas * 2;
    Buku* temp = new Buku[kapasitasBaru];
    for (int i = 0; i < d.n; i++) {
        temp[i] = d.data[i];
    }
    delete[] d.data;
    d.data = temp;
    d.kapasitas = kapasitasBaru;
}

// Mengembalikan alamat memori (pointer) dari struct Buku agar bisa langsung diubah oleh pemanggil
Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) {
            return &d.data[i];
        }
    }
    return nullptr;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    // Mencegah duplikasi kode buku
    if (cariKode(d, b.kode) != nullptr) {
        return false;
    }
    // Memicu pembesaran kapasitas otomatis jika jumlah data menyentuh batas kapasitas
    if (d.n == d.kapasitas) {
        perbesarBuku(d);
    }
    d.data[d.n] = b;
    d.n++;
    return true;
}

bool ubahBuku(DaftarBuku& d, const string& kode, const string& judulBaru, const string& penulisBaru, int kategoriBaru, int tahunBaru, int stokBaru) {
    Buku* target = cariKode(d, kode);
    if (target == nullptr) {
        return false;
    }
    // Mengubah isi struct secara langsung melalui operator panah (->) pada pointer
    target->judul = judulBaru;
    target->penulis = penulisBaru;
    target->kategori = kategoriBaru;
    target->tahun = tahunBaru;
    target->stok = stokBaru;
    return true;
}

bool hapusBuku(DaftarBuku& d, const string& kode) {
    int indeks = -1;
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) {
            indeks = i;
            break;
        }
    }
    if (indeks == -1) {
        return false;
    }
    // Menutup celah indeks yang dihapus dengan menggeser elemen di kanannya ke kiri
    for (int i = indeks; i < d.n - 1; i++) {
        d.data[i] = d.data[i + 1];
    }
    d.n--;
    return true;
}

// Mengubah seluruh karakter string menjadi huruf kecil agar pencarian judul tidak peka huruf kapital
string keHurufKecil(const string& teks) {
    string hasil = teks;
    for (size_t i = 0; i < hasil.length(); i++) {
        hasil[i] = tolower(static_cast<unsigned char>(hasil[i]));
    }
    return hasil;
}

void cariJudul(const DaftarBuku& d, const string& kata) {
    string kataKecil = keHurufKecil(kata);
    bool ketemu = false;
    cout << "\nHasil pencarian judul \"" << kata << "\":\n";
    for (int i = 0; i < d.n; i++) {
        string judulKecil = keHurufKecil(d.data[i].judul);
        // Mengecek apakah kata kunci merupakan substring dari judul buku
        if (judulKecil.find(kataKecil) != string::npos) {
            cout << "- [" << d.data[i].kode << "] " << d.data[i].judul
                 << " (" << d.data[i].penulis << ") | Stok: " << d.data[i].stok << "\n";
            ketemu = true;
        }
    }
    if (!ketemu) {
        cout << ">> Buku tidak ditemukan.\n";
    }
}

// Selection sort manual: mencari indeks kode terkecil lalu menukar seluruh isi struct Buku
void urutkanKode(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < d.n; j++) {
            if (d.data[j].kode < d.data[minIdx].kode) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            Buku tukar = d.data[i];
            d.data[i] = d.data[minIdx];
            d.data[minIdx] = tukar;
        }
    }
}

void urutkanJudul(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < d.n; j++) {
            if (keHurufKecil(d.data[j].judul) < keHurufKecil(d.data[minIdx].judul)) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            Buku tukar = d.data[i];
            d.data[i] = d.data[minIdx];
            d.data[minIdx] = tukar;
        }
    }
}

// Mengurutkan secara descending (terbesar ke terkecil) berdasarkan totalDipinjam
void urutkanPopuler(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < d.n; j++) {
            if (d.data[j].totalDipinjam > d.data[maxIdx].totalDipinjam) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            Buku tukar = d.data[i];
            d.data[i] = d.data[maxIdx];
            d.data[maxIdx] = tukar;
        }
    }
}

// Fungsi rekursif 1: membagi ruang pencarian menjadi dua setiap pemanggilan fungsi
// Base case 1: kiri > kanan (data tidak ada), Base case 2: arr[tengah].kode == kode (ketemu)
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) {
        return -1;
    }
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) {
        return tengah;
    } else if (arr[tengah].kode > kode) {
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    } else {
        return binarySearchKode(arr, tengah + 1, kanan, kode);
    }
}

void tampilkanDaftarBuku(const DaftarBuku& d, const string namaKategori[]) {
    if (d.n == 0) {
        cout << ">> Data buku masih kosong.\n";
        return;
    }
    cout << "\nKode     Judul                     Penulis           Kategori       Thn   Stok  Dipinjam\n";
    for (int i = 0; i < d.n; i++) {
        cout << left << setw(9) << d.data[i].kode
             << setw(26) << d.data[i].judul.substr(0, 24)
             << setw(18) << d.data[i].penulis.substr(0, 16)
             << setw(15) << namaKategori[d.data[i].kategori]
             << setw(6) << d.data[i].tahun
             << setw(6) << d.data[i].stok
             << d.data[i].totalDipinjam << "x\n";
    }
}