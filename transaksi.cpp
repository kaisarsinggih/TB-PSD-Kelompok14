// transaksi.cpp - Modul Transaksi (Mahasiswa B):  kelola transaksi
#include <iostream>
#include <iomanip>
#include "sipus.h"

using namespace std;

void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    d.n = 0;
    d.kapasitas = kapasitasAwal;
    d.data = new Transaksi[d.kapasitas];
}

void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

void perbesarTransaksi(DaftarTransaksi& d) {
    int kapasitasBaru = d.kapasitas * 2;
    Transaksi* temp = new Transaksi[kapasitasBaru];
    for (int i = 0; i < d.n; i++) {
        temp[i] = d.data[i];
    }
    delete[] d.data;
    d.data = temp;
    d.kapasitas = kapasitasBaru;
}

// Mengonversi tanggal kalender menjadi jumlah hari mutlak agar selisih lintas bulan/tahun akurat
int hitungTotalHari(const Tanggal& t) {
    int hariBulan[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int total = t.tahun * 365 + t.hari;
    for (int i = 0; i < t.bulan - 1; i++) {
        total += hariBulan[i];
    }
    int thn = t.tahun;
    if (t.bulan <= 2) thn--;
    total += thn / 4 - thn / 100 + thn / 400;
    return total;
}

int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return hitungTotalHari(akhir) - hitungTotalHari(awal);
}

// Menambahkan 7 hari ke tanggal pinjam dan menyesuaikan pergantian bulan atau tahun
Tanggal hitungBatasKembali(const Tanggal& tglPinjam, int lamaHari) {
    int hariBulan[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    Tanggal hasil = tglPinjam;
    hasil.hari += lamaHari;

    while (true) {
        int maksHari = hariBulan[hasil.bulan - 1];
        if (hasil.bulan == 2 && ((hasil.tahun % 4 == 0 && hasil.tahun % 100 != 0) || (hasil.tahun % 400 == 0))) {
            maksHari = 29;
        }
        if (hasil.hari <= maksHari) break;
        hasil.hari -= maksHari;
        hasil.bulan++;
        if (hasil.bulan > 12) {
            hasil.bulan = 1;
            hasil.tahun++;
        }
    }
    return hasil;
}

// Menerima 3 daftar sebagai reference agar bisa mengubah transaksi, stok buku, dan pinjaman anggota sekaligus
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a, const string& idAg, const string& kodeBk, const Tanggal& tgl) {
    Anggota* ag = cariAnggota(a, idAg);
    Buku* bk = cariKode(b, kodeBk);

    // Validasi 3 aturan bisnis: ID & kode terdaftar, stok > 0, pinjaman aktif < 3
    if (ag == nullptr || bk == nullptr) return false;
    if (bk->stok <= 0) return false;
    if (ag->sedangPinjam >= MAKS_PINJAM) return false;

    if (t.n == t.kapasitas) {
        perbesarTransaksi(t);
    }

    Transaksi baru;
    baru.nomor = t.n + 1;
    baru.idAnggota = idAg;
    baru.kodeBuku = kodeBk;
    baru.tglPinjam = tgl;
    baru.tglKembali = {0, 0, 0};
    baru.selesai = false;
    baru.denda = 0;

    t.data[t.n] = baru;
    t.n++;

    // Memperbarui data asli di memori menggunakan pointer
    bk->stok--;
    bk->totalDipinjam++;
    ag->sedangPinjam++;

    return true;
}

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a, int nomor, const Tanggal& tgl) {
    if (nomor < 1 || nomor > t.n) return false;

    // Menggunakan reference agar perubahan status dan denda langsung tersimpan ke array transaksi
    Transaksi& tr = t.data[nomor - 1];
    if (tr.selesai) return false;

    int durasi = selisihHari(tr.tglPinjam, tgl);
    if (durasi < 0) return false;

    // Menghitung denda Rp1.000/hari jika durasi peminjaman melebihi 7 hari
    int terlambat = durasi - LAMA_PINJAM;
    if (terlambat > 0) {
        tr.denda = terlambat * DENDA_HARIAN;
    } else {
        tr.denda = 0;
    }

    tr.tglKembali = tgl;
    tr.selesai = true;

    Buku* bk = cariKode(b, tr.kodeBuku);
    Anggota* ag = cariAnggota(a, tr.idAnggota);
    if (bk != nullptr) bk->stok++;
    if (ag != nullptr && ag->sedangPinjam > 0) ag->sedangPinjam--;

    return true;
}

// Fungsi rekursif 2: menjumlahkan denda dari elemen terakhir menuju indeks 0
// Base case: saat n <= 0, mengembalikan 0
int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) {
        return 0;
    }
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

// Fungsi rekursif 3: menelusuri transaksi dari indeks 0 hingga n-1 untuk mencetak riwayat anggota
// Base case: saat indeks >= n, rekursi berhenti
void riwayatAnggotaRekursif(const Transaksi arr[], int indeks, int n, const string& idAnggota) {
    if (indeks >= n) {
        return;
    }
    if (arr[indeks].idAnggota == idAnggota) {
        cout << "- Trx #" << arr[indeks].nomor
             << " | Buku: " << arr[indeks].kodeBuku
             << " | Pinjam: " << arr[indeks].tglPinjam.hari << "/" << arr[indeks].tglPinjam.bulan << "/" << arr[indeks].tglPinjam.tahun
             << " | Status: " << (arr[indeks].selesai ? "Kembali" : "Dipinjam")
             << " | Denda: Rp" << arr[indeks].denda << "\n";
    }
    riwayatAnggotaRekursif(arr, indeks + 1, n, idAnggota);
}

// Mengisi array 2D rekap[kategori][bulan] berdasarkan seluruh riwayat transaksi peminjaman
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b, int rekap[][JML_BULAN]) {
    for (int i = 0; i < JML_KATEGORI; i++) {
        for (int j = 0; j < JML_BULAN; j++) {
            rekap[i][j] = 0;
        }
    }

    for (int i = 0; i < t.n; i++) {
        int bulanIdx = t.data[i].tglPinjam.bulan - 1;
        if (bulanIdx < 0 || bulanIdx >= JML_BULAN) continue;

        int katIdx = -1;
        for (int k = 0; k < b.n; k++) {
            if (b.data[k].kode == t.data[i].kodeBuku) {
                katIdx = b.data[k].kategori;
                break;
            }
        }
        if (katIdx >= 0 && katIdx < JML_KATEGORI) {
            rekap[katIdx][bulanIdx]++;
        }
    }
}

void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]) {
    string namaBulan[JML_BULAN] = {"Jan", "Feb", "Mar", "Apr", "Mei", "Jun", "Jul", "Ags", "Sep", "Okt", "Nov", "Des"};
    int totalKolom[JML_BULAN] = {0};
    int grandTotal = 0;
    int katPopuler = 0;
    int maksKat = -1;

    cout << "\nREKAP PEMINJAMAN BULANAN\n";
    cout << left << setw(14) << "Kategori";
    for (int j = 0; j < JML_BULAN; j++) {
        cout << right << setw(5) << namaBulan[j];
    }
    cout << right << setw(7) << "Total\n";

    for (int i = 0; i < JML_KATEGORI; i++) {
        int totalBaris = 0;
        cout << left << setw(14) << namaKategori[i];
        for (int j = 0; j < JML_BULAN; j++) {
            cout << right << setw(5) << rekap[i][j];
            totalBaris += rekap[i][j];
            totalKolom[j] += rekap[i][j];
        }
        cout << right << setw(7) << totalBaris << "\n";

        // Mencari kategori dengan total peminjaman tertinggi
        if (totalBaris > maksKat) {
            maksKat = totalBaris;
            katPopuler = i;
        }
    }

    cout << left << setw(14) << "Total";
    for (int j = 0; j < JML_BULAN; j++) {
        cout << right << setw(5) << totalKolom[j];
        grandTotal += totalKolom[j];
    }
    cout << right << setw(7) << grandTotal << "\n";
    cout << ">> Kategori terpopuler: " << namaKategori[katPopuler] << " (" << maksKat << " peminjaman)\n";
}