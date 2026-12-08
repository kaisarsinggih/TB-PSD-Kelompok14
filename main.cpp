#include <iostream>
#include <limits>
#include "sipus.h"

using namespace std;

// Validasi input angka agar program tidak infinite loop jika user salah mengetik huruf
int bacaInt(const string& pesan) {
    int nilai;
    while (true) {
        cout << pesan;
        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cout << ">> Input tidak valid! Masukkan angka.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Mengecek apakah buku masih tercatat dalam transaksi yang belum dikembalikan
bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kodeBuku) {
    for (int i = 0; i < t.n; i++) {
        if (!t.data[i].selesai && t.data[i].kodeBuku == kodeBuku) {
            return true;
        }
    }
    return false;
}

bool validasiTanggal(const Tanggal& t) {
    if (t.tahun < 2000 || t.tahun > 2100) return false;
    if (t.bulan < 1 || t.bulan > 12) return false;
    if (t.hari < 1 || t.hari > 31) return false;
    return true;
}

void menuKelolaBuku(DaftarBuku& buku, const DaftarTransaksi& transaksi, const string namaKategori[]) {
    cout << "\n1. Tambah Buku | 2. Ubah Buku | 3. Hapus Buku\n";
    int sub = bacaInt("Pilih: ");

    if (sub == 1) {
        Buku b;
        cout << "Kode buku (misal BK-001): ";
        getline(cin, b.kode);
        cout << "Judul buku              : ";
        getline(cin, b.judul);
        cout << "Penulis                 : ";
        getline(cin, b.penulis);
        cout << "Kategori (0:Pemrograman, 1:Basis Data, 2:Jaringan, 3:Matematika, 4:Umum)\n";
        b.kategori = bacaInt("Pilih kategori (0-4)    : ");
        if (b.kategori < 0 || b.kategori >= JML_KATEGORI) {
            cout << ">> Kategori tidak valid.\n";
            return;
        }
        b.tahun = bacaInt("Tahun terbit            : ");
        b.stok = bacaInt("Jumlah stok             : ");
        if (b.stok < 0) {
            cout << ">> Stok tidak boleh negatif.\n";
            return;
        }
        b.totalDipinjam = 0;

        if (tambahBuku(buku, b)) {
            cout << ">> Buku berhasil ditambahkan.\n";
        } else {
            cout << ">> Gagal: Kode buku sudah terdaftar.\n";
        }
    } else if (sub == 2) {
        string kode, judul, penulis;
        cout << "Masukkan kode buku yang diubah: ";
        getline(cin, kode);
        if (cariKode(buku, kode) == nullptr) {
            cout << ">> Kode buku tidak ditemukan.\n";
            return;
        }
        cout << "Judul baru   : ";
        getline(cin, judul);
        cout << "Penulis baru : ";
        getline(cin, penulis);
        int kat = bacaInt("Kategori baru (0-4): ");
        if (kat < 0 || kat >= JML_KATEGORI) {
            cout << ">> Kategori tidak valid.\n";
            return;
        }
        int thn = bacaInt("Tahun baru   : ");
        int stk = bacaInt("Stok baru    : ");
        if (stk < 0) {
            cout << ">> Stok tidak valid.\n";
            return;
        }
        ubahBuku(buku, kode, judul, penulis, kat, thn, stk);
        cout << ">> Data buku berhasil diperbarui.\n";
    } else if (sub == 3) {
        string kode;
        cout << "Masukkan kode buku yang dihapus: ";
        getline(cin, kode);
        // Melindungi integritas riwayat transaksi aktif dengan melarang hapus buku yang sedang dipinjam
        if (bukuSedangDipinjam(transaksi, kode)) {
            cout << ">> Gagal: Buku masih dalam status dipinjam!\n";
            return;
        }
        if (hapusBuku(buku, kode)) {
            cout << ">> Buku berhasil dihapus.\n";
        } else {
            cout << ">> Gagal: Kode buku tidak ditemukan.\n";
        }
    }
}

void menuKelolaAnggota(DaftarAnggota& anggota) {
    cout << "\n1. Tambah Anggota | 2. Ubah Anggota | 3. Tampilkan Semua Anggota\n";
    int sub = bacaInt("Pilih: ");

    if (sub == 1) {
        Anggota a;
        cout << "ID Anggota (misal AG-001): ";
        getline(cin, a.id);
        cout << "Nama lengkap             : ";
        getline(cin, a.nama);
        cout << "Program studi            : ";
        getline(cin, a.prodi);
        a.sedangPinjam = 0;

        if (tambahAnggota(anggota, a)) {
            cout << ">> Anggota berhasil ditambahkan.\n";
        } else {
            cout << ">> Gagal: ID anggota sudah digunakan.\n";
        }
    } else if (sub == 2) {
        string id, nama, prodi;
        cout << "Masukkan ID anggota: ";
        getline(cin, id);
        if (cariAnggota(anggota, id) == nullptr) {
            cout << ">> ID anggota tidak ditemukan.\n";
            return;
        }
        cout << "Nama baru  : ";
        getline(cin, nama);
        cout << "Prodi baru : ";
        getline(cin, prodi);
        ubahAnggota(anggota, id, nama, prodi);
        cout << ">> Data anggota berhasil diperbarui.\n";
    } else if (sub == 3) {
        tampilkanDaftarAnggota(anggota);
    }
}

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;

    // Kapasitas awal diset 4 sesuai ketentuan agar pembesaran array langsung teruji saat demo
    inisialisasi(buku, 4);
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);

    const string namaKategori[JML_KATEGORI] = {
        "Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"
    };

    int pilihan;
    do {
        cout << "\nSiPus: Perpustakaan Mini\n"
             << "1. Kelola Buku        5. Kembalikan Buku\n"
             << "2. Kelola Anggota     6. Cari Buku\n"
             << "3. Daftar Buku        7. Laporan Bulanan & Denda\n"
             << "4. Pinjam Buku        0. Keluar\n";
        pilihan = bacaInt("Pilihan: ");

        switch (pilihan) {
            case 1:
                menuKelolaBuku(buku, transaksi, namaKategori);
                break;
            case 2:
                menuKelolaAnggota(anggota);
                break;
            case 3: {
                cout << "\nUrutkan berdasarkan: 1. Kode | 2. Judul | 3. Terpopuler | 4. Tanpa Urut\n";
                int u = bacaInt("Pilih: ");
                if (u == 1) urutkanKode(buku);
                else if (u == 2) urutkanJudul(buku);
                else if (u == 3) urutkanPopuler(buku);
                tampilkanDaftarBuku(buku, namaKategori);
                break;
            }
            case 4: {
                string idAg, kodeBk;
                Tanggal tgl;
                cout << "ID anggota : ";
                getline(cin, idAg);
                cout << "Kode buku  : ";
                getline(cin, kodeBk);
                cout << "Tanggal (DD MM YYYY): ";
                if (!(cin >> tgl.hari >> tgl.bulan >> tgl.tahun) || !validasiTanggal(tgl)) {
                    cout << ">> Format tanggal tidak valid.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if (pinjamBuku(transaksi, buku, anggota, idAg, kodeBk, tgl)) {
                    Tanggal batas = hitungBatasKembali(tgl, LAMA_PINJAM);
                    cout << ">> Berhasil. Nomor transaksi: " << transaksi.n << "\n";
                    cout << ">> Batas kembali: " << batas.hari << "/" << batas.bulan << "/" << batas.tahun << " (7 hari)\n";
                } else {
                    cout << ">> Peminjaman ditolak (cek ID, kode buku, stok habis, atau batas 3 buku tercapai).\n";
                }
                break;
            }
            case 5: {
                int noTrx = bacaInt("Nomor transaksi: ");
                Tanggal tglKembali;
                cout << "Tanggal kembali (DD MM YYYY): ";
                if (!(cin >> tglKembali.hari >> tglKembali.bulan >> tglKembali.tahun) || !validasiTanggal(tglKembali)) {
                    cout << ">> Format tanggal tidak valid.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if (kembalikanBuku(transaksi, buku, anggota, noTrx, tglKembali)) {
                    int denda = transaksi.data[noTrx - 1].denda;
                    cout << ">> Pengembalian berhasil. Denda keterlambatan: Rp" << denda << "\n";
                } else {
                    cout << ">> Gagal: Nomor transaksi tidak valid, sudah kembali, atau tanggal salah.\n";
                }
                break;
            }
            case 6: {
                cout << "\nCari berdasarkan: 1. Kode (Binary Search) | 2. Potongan Judul\n";
                int c = bacaInt("Pilih: ");
                if (c == 1) {
                    string kode;
                    cout << "Masukkan kode buku: ";
                    getline(cin, kode);
                    // Syarat mutlak binary search: data harus diurutkan terlebih dahulu
                    urutkanKode(buku);
                    int pos = binarySearchKode(buku.data, 0, buku.n - 1, kode);
                    if (pos != -1) {
                        cout << ">> Ditemukan: [" << buku.data[pos].kode << "] "
                             << buku.data[pos].judul << " | Stok: " << buku.data[pos].stok << "\n";
                    } else {
                        cout << ">> Buku dengan kode " << kode << " tidak ditemukan.\n";
                    }
                } else if (c == 2) {
                    string kata;
                    cout << "Masukkan kata kunci judul: ";
                    getline(cin, kata);
                    cariJudul(buku, kata);
                }
                break;
            }
            case 7: {
                int rekap[JML_KATEGORI][JML_BULAN];
                isiRekap(transaksi, buku, rekap);
                tampilRekap(rekap, namaKategori);

                cout << "\nTotal denda seluruh transaksi (Rekursif): Rp"
                     << totalDendaRekursif(transaksi.data, transaksi.n) << "\n";

                string idCek;
                cout << "Lihat riwayat anggota (masukkan ID atau tekan Enter untuk lewati): ";
                getline(cin, idCek);
                if (!idCek.empty()) {
                    cout << "Riwayat transaksi " << idCek << ":\n";
                    riwayatAnggotaRekursif(transaksi.data, 0, transaksi.n, idCek);
                }
                break;
            }
            case 0:
                cout << "Terima kasih telah menggunakan SiPus.\n";
                break;
            default:
                cout << ">> Pilihan menu tidak tersedia.\n";
        }
    } while (pilihan != 0);

    // Membebaskan seluruh alokasi heap sebelum program keluar agar bersih di Valgrind/ASan
    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);

    return 0;
}