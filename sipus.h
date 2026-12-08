#ifndef SIPUS_H
#define SIPUS_H

#include <string>
using namespace std;

// Konstanta aturan bisnis perpustakaan agar mudah diubah jika dosen meminta modifikasi saat demo
const int JML_KATEGORI = 5;
const int JML_BULAN = 12;
const int MAKS_PINJAM = 3;
const int DENDA_HARIAN = 1000;
const int LAMA_PINJAM = 7;

// Struct Tanggal dipakai sebagai struct bersarang di dalam struct Transaksi
struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

struct Buku {
    string kode;
    string judul;
    string penulis;
    int kategori;
    int tahun;
    int stok;
    int totalDipinjam;
};

struct Anggota {
    string id;
    string nama;
    string prodi;
    int sedangPinjam;
};

struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali;
    bool selesai;
    int denda;
};

// Pembungkus array dinamis: menyimpan pointer ke heap, jumlah isi (n), dan batas kapasitas
struct DaftarBuku {
    Buku* data;
    int n;
    int kapasitas;
};

struct DaftarAnggota {
    Anggota* data;
    int n;
    int kapasitas;
};

struct DaftarTransaksi {
    Transaksi* data;
    int n;
    int kapasitas;
};

// Prototipe Modul Buku (Mahasiswa A)
// Parameter menggunakan const reference untuk fungsi yang hanya membaca data agar hemat memori dan aman
void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool ubahBuku(DaftarBuku& d, const string& kode, const string& judulBaru, const string& penulisBaru, int kategoriBaru, int tahunBaru, int stokBaru);
bool hapusBuku(DaftarBuku& d, const string& kode);
Buku* cariKode(DaftarBuku& d, const string& kode);
void cariJudul(const DaftarBuku& d, const string& kata);
void urutkanKode(DaftarBuku& d);
void urutkanJudul(DaftarBuku& d);
void urutkanPopuler(DaftarBuku& d);
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode);
void tampilkanDaftarBuku(const DaftarBuku& d, const string namaKategori[]);