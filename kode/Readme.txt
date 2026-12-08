## SiPus - Sistem Peminjaman Perpustakaan Mini
Nomor Kelompok : 14
Anggota 1      : Raffi Azka Putra Arifin (260530911139)
Anggota 2      : Kaisar Singgih Suta Pratama (260530911042)
Kelas          : Pemrograman dan Struktur Data (E)
Repositori Git : https://github.com/kaisarsinggih/TB-PSD-Kelompok14.git

### Pembagian Peran
- Anggota 1 sebagai Mahasiswa A (Modul Data): Kelola Buku (F1), Pencarian Buku & Binary Search Rekursif (F5), Pengurutan Manual (F6), Memori Dinamis DaftarBuku
- Anggota 2 sebagai Mahasiswa B (Modul Transaksi & Laporan): Kelola Anggota (F2), Peminjaman (F3), Pengembalian (F4), Laporan 2D (F7), Rekursi Denda & Riwayat (F8), Memori Dinamis DaftarAnggota & DaftarTransaksi

## Persyaratan
- Kompilator GCC/MinGW dengan dukungan C++17.
- Jalankan perintah berikut dari folder kode.

### Kompilasi Program
g++ -std=c++17 -Wall main.cpp buku.cpp anggota.cpp transaksi.cpp -o sipus

### Menjalankan Program (PowerShell)
.\sipus.exe

### Kompilasi dan Pengujian Fungsional
g++ uji.cpp anggota.cpp buku.cpp transaksi.cpp -o uji.exe
.\uji.exe