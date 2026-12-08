#include <iostream>
#include "sipus.h"

using namespace std;

int lulus = 0, gagal = 0;

void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

int main() {
    DaftarBuku b;
    DaftarAnggota a;
    DaftarTransaksi t;

    inisialisasi(b, 2);
    inisialisasi(a, 2);
    inisialisasi(t, 2);

    // Uji 1 & 2: Tambah buku & pembesaran kapasitas
    tambahBuku(b, {"BK-003", "Basis Data", "Sari", 1, 2022, 2, 0});
    tambahBuku(b, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0});
    tambahBuku(b, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0});
    cek(b.n == 3 && b.kapasitas >= 3, "F1: Array dinamis buku membesar otomatis");

    // Uji 3: Tolak kode buku ganda
    cek(!tambahBuku(b, {"BK-001", "Duplikat", "Anonim", 0, 2020, 1, 0}), "F1: Kode buku ganda ditolak");

    // Uji 4: Ubah data buku
    cek(ubahBuku(b, "BK-002", "Struktur Data Lanjut", "Wati", 0, 2025, 3), "F1: Ubah data buku berhasil");

    // Uji 5 & 6: Pengurutan manual & Binary search rekursif
    urutkanKode(b);
    cek(b.data[0].kode == "BK-001" && b.data[2].kode == "BK-003", "F6: Pengurutan kode manual");
    cek(binarySearchKode(b.data, 0, b.n - 1, "BK-003") == 2, "F5: Binary search rekursif (ditemukan)");
    cek(binarySearchKode(b.data, 0, b.n - 1, "BK-999") == -1, "F5: Binary search rekursif (tidak ada)");

    // Uji 7 & 8: Kelola anggota
    tambahAnggota(a, {"AG-001", "Andi", "Informatika", 0});
    tambahAnggota(a, {"AG-002", "Bela", "Sistem Informasi", 0});
    cek(a.n == 2, "F2: Tambah data anggota berhasil");
    cek(!tambahAnggota(a, {"AG-001", "Andi 2", "TI", 0}), "F2: ID anggota ganda ditolak");

    // Uji 9: Peminjaman valid
    Tanggal tglPinjam = {1, 11, 2026};
    cek(pinjamBuku(t, b, a, "AG-001", "BK-001", tglPinjam), "F3: Peminjaman valid berhasil");

    // Uji 10: Peminjaman gagal karena stok habis (BK-001 stok awal 1)
    cek(!pinjamBuku(t, b, a, "AG-002", "BK-001", tglPinjam), "F3: Peminjaman ditolak jika stok 0");

    // Uji 11: Peminjaman gagal karena melebihi batas 3 buku
    tambahBuku(b, {"BK-004", "Jaringan Komputer", "Dedi", 2, 2021, 5, 0});
    pinjamBuku(t, b, a, "AG-001", "BK-002", tglPinjam);
    pinjamBuku(t, b, a, "AG-001", "BK-003", tglPinjam); // Buku ke-3 AG-001
    cek(!pinjamBuku(t, b, a, "AG-001", "BK-004", tglPinjam), "F3: Peminjaman buku ke-4 ditolak");

    // Uji 12: Pengembalian tepat waktu (0 denda)
    Tanggal tglTepat = {8, 11, 2026}; // Pas 7 hari
    cek(kembalikanBuku(t, b, a, 1, tglTepat) && t.data[0].denda == 0, "F4: Pengembalian tepat waktu (denda Rp0)");

    // Uji 13: Pengembalian terlambat 3 hari (denda Rp3.000)
    Tanggal tglTelat = {11, 11, 2026}; // 10 hari -> telat 3 hari
    cek(kembalikanBuku(t, b, a, 2, tglTelat) && t.data[1].denda == 3000, "F4: Pengembalian terlambat 3 hari (denda Rp3000)");

    // Uji 14: Total denda rekursif
    cek(totalDendaRekursif(t.data, t.n) == 3000, "F8: Total denda rekursif akurat");

    // Uji 15: Rekapitulasi array 2D
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap);
    cek(rekap[0][10] == 2 && rekap[1][10] == 1, "F7: Rekap array 2D kategori x bulan sesuai");

    // Uji 16: Hapus buku dan pembebasan memori
    cek(hapusBuku(b, "BK-001"), "F1: Hapus buku berhasil");
    bebaskan(b);
    bebaskan(a);
    bebaskan(t);
    cek(b.data == nullptr && a.data == nullptr && t.data == nullptr, "Memori dinamis dibebaskan tanpa bocor");

    cout << "\nRingkasan: " << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}