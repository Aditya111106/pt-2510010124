#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <chrono>
#include <ctime>
#include <sstream>

using namespace std;

const int MAKS_SISWA = 26;
const int IURAN_MINGGUAN = 5000;

// Prototipe fungsi
int bacaBulat(const string& pesan, int bawah, int atas);
string tanggalHariIni();
string kunciMingguIni();
void tampilkanDaftar(const string nama[], const bool sudah_bayar[],
                     const string tanggal[], int jumlah);
void catatPembayaran(const string nama[], bool sudah_bayar[],
                     string tanggal[], string minggu_bayar[], int jumlah);
void tampilkanBelumBayar(const string nama[], const bool sudah_bayar[], int jumlah);
int hitungTotalKas(const bool sudah_bayar[], int jumlah);
void tampilkanRekap(const string nama[], const bool sudah_bayar[],
                    const string tanggal[], int jumlah);

// main hanya mengatur menu dan memanggil fungsi.
int main() {
    string nama[MAKS_SISWA] = {
        "Adit", "Syahrul", "Jihan", "Nadia", "Ega",
        "Fajar", "Ridho", "Syidda", "Adet", "Alza",
        "Selvi", "Sefti", "Azkia", "Rafi", "Manda",
        "Alvin", "Bintang", "Iky", "Hafi", "Doni",
        "Fajeri", "Arya", "Azmi", "Nazmi", "Adha",
        "Ali"
    };

    bool sudah_bayar[MAKS_SISWA] = {};
    string tanggal[MAKS_SISWA] = {};
    string minggu_bayar[MAKS_SISWA] = {};
    const int jumlah_siswa = MAKS_SISWA;

    // Status pembayaran dihitung berdasarkan minggu berjalan.
    const string minggu_sekarang = kunciMingguIni();
    for (int i = 0; i < jumlah_siswa; i++) {
        if (minggu_bayar[i] != minggu_sekarang) {
            sudah_bayar[i] = false;
        }
    }

    int pilihan = 0;
    do {
        cout << "\n=== SISTEM PENGELOLAAN KAS KELAS TI B ===\n";
        cout << "Iuran mingguan: " << "Rp" << IURAN_MINGGUAN << '\n';
        cout << "Jumlah siswa  : " << jumlah_siswa << '\n';
        cout << "1. Tampilkan daftar siswa\n";
        cout << "2. Catat pembayaran\n";
        cout << "3. Lihat siswa belum membayar\n";
        cout << "4. Lihat rekap dan total kas\n";
        cout << "0. Keluar\n";

        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tampilkanDaftar(nama, sudah_bayar, tanggal, jumlah_siswa);
                break;
            case 2:
                catatPembayaran(nama, sudah_bayar, tanggal,
                                minggu_bayar, jumlah_siswa);
                break;
            case 3:
                tampilkanBelumBayar(nama, sudah_bayar, jumlah_siswa);
                break;
            case 4:
                tampilkanRekap(nama, sudah_bayar, tanggal, jumlah_siswa);
                break;
            case 0:
                cout << "Program kas kelas selesai. Terima kasih.\n";
                break;
        }
    } while (pilihan != 0);

    return 0;
}

// Membaca bilangan bulat dan menolak input di luar rentang atau bukan angka.
int bacaBulat(const string& pesan, int bawah, int atas) {
    int nilai;
    while (true) {
        cout << pesan << " (" << bawah << "-" << atas << "): ";
        if (cin >> nilai && nilai >= bawah && nilai <= atas) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }

        cout << "Input tidak valid. Masukkan bilangan " << bawah
             << " sampai " << atas << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Mengambil tanggal komputer dengan format DD-MM-YYYY.
string tanggalHariIni() {
    const auto sekarang = chrono::system_clock::now();
    const time_t waktu = chrono::system_clock::to_time_t(sekarang);
    tm* lokal = localtime(&waktu);

    if (lokal == nullptr) {
        return "Tanggal tidak tersedia";
    }

    string hasil = to_string(lokal->tm_mday) + "-" +
                   to_string(lokal->tm_mon + 1) + "-" +
                   to_string(lokal->tm_year + 1900);
    return hasil;
}

// Menghasilkan identitas minggu berdasarkan tanggal hari ini (Senin sebagai awal minggu).
string kunciMingguIni() {
    using namespace chrono;
    const sys_days hari_ini = floor<days>(system_clock::now());
    const weekday hari(hari_ini);
    const unsigned nomor_hari = hari.iso_encoding(); // Senin=1 ... Minggu=7
    const sys_days senin = hari_ini - days(nomor_hari - 1);
    return to_string(senin.time_since_epoch().count());
}

// Menampilkan seluruh siswa beserta status pembayaran minggu berjalan.
void tampilkanDaftar(const string nama[], const bool sudah_bayar[],
                     const string tanggal[], int jumlah) {
    cout << "\n--- DAFTAR PEMBAYARAN KAS ---\n";
    cout << left << setw(4) << "No" << setw(20) << "Nama"
         << setw(18) << "Status" << "Tanggal\n";
    for (int i = 0; i < jumlah; i++) {
        cout << left << setw(4) << i + 1 << setw(20) << nama[i]
             << setw(18) << (sudah_bayar[i] ? "Sudah bayar" : "Belum bayar")
             << (sudah_bayar[i] ? tanggal[i] : "-") << '\n';
    }
}

// Mencatat pembayaran seorang siswa dan memperbarui larik yang berkaitan.
void catatPembayaran(const string nama[], bool sudah_bayar[],
                     string tanggal[], string minggu_bayar[], int jumlah) {
    const string minggu_sekarang = kunciMingguIni();

    // Jika minggu berganti, status siswa yang belum membayar pada minggu ini menjadi false.
    for (int i = 0; i < jumlah; i++) {
        if (minggu_bayar[i] != minggu_sekarang) {
            sudah_bayar[i] = false;
        }
    }

    cout << "\n--- CATAT PEMBAYARAN ---\n";
    for (int i = 0; i < jumlah; i++) {
        cout << i + 1 << ". " << nama[i] << '\n';
    }

    const int nomor = bacaBulat("Nomor siswa", 1, jumlah);
    const int indeks = nomor - 1;

    if (sudah_bayar[indeks] && minggu_bayar[indeks] == minggu_sekarang) {
        cout << nama[indeks] << " sudah membayar pada minggu ini.\n";
        return;
    }

    cout << "Nominal pembayaran: Rp" << IURAN_MINGGUAN << '\n';
    sudah_bayar[indeks] = true;
    tanggal[indeks] = tanggalHariIni();
    minggu_bayar[indeks] = minggu_sekarang;
    cout << "Pembayaran " << nama[indeks] << " berhasil dicatat pada "
         << tanggal[indeks] << ".\n";
}

// Menampilkan siswa yang statusnya belum membayar pada minggu berjalan.
void tampilkanBelumBayar(const string nama[], const bool sudah_bayar[], int jumlah) {
    cout << "\n--- SISWA BELUM MEMBAYAR ---\n";
    int belum = 0;
    for (int i = 0; i < jumlah; i++) {
        if (!sudah_bayar[i]) {
            cout << ++belum << ". " << nama[i] << '\n';
        }
    }
    if (belum == 0) {
        cout << "Semua siswa sudah membayar.\n";
    } else {
        cout << "Jumlah siswa belum membayar: " << belum << '\n';
    }
}

// Menghitung uang kas berdasarkan jumlah siswa yang sudah membayar.
int hitungTotalKas(const bool sudah_bayar[], int jumlah) {
    int total = 0;
    for (int i = 0; i < jumlah; i++) {
        if (sudah_bayar[i]) {
            total += IURAN_MINGGUAN;
        }
    }
    return total;
}

// Menampilkan ringkasan pembayaran dan total kas minggu berjalan.
void tampilkanRekap(const string nama[], const bool sudah_bayar[],
                    const string tanggal[], int jumlah) {
    (void)nama;
    (void)tanggal;
    int sudah = 0;
    for (int i = 0; i < jumlah; i++) {
        if (sudah_bayar[i]) {
            sudah++;
        }
    }

    const int total = hitungTotalKas(sudah_bayar, jumlah);
    cout << "\n--- REKAP KAS MINGGU INI ---\n";
    cout << "Siswa sudah membayar : " << sudah << '\n';
    cout << "Siswa belum membayar: " << jumlah - sudah << '\n';
    cout << "Total kas terkumpul  : Rp" << total << '\n';
    cout << "Target kas mingguan : Rp" << jumlah * IURAN_MINGGUAN << '\n';
}
