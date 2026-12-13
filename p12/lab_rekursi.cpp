// Laboratorium Rekursi: kerangka mengikuti pola Pertemuan 11. main dan menu sudah lengkap; bacaBulat,
// faktorial, dan jumlahDeret sudah jadi sebagai contoh. Empat fungsi lainnya masih stub (TODO 1 sampai 4):
// isi masing-masing dengan base case dan recursive case. Sampai selesai, baseline memberi warning
// unused parameter; itu ukuran kemajuan.
#include <iostream>
#include <string>

using namespace std;

int bacaBulat(string label, int bawah, int atas);
int faktorial(int n);
int jumlahDeret(int n);
int pangkat(int basis, int n);
bool palindrom(string s, int kiri, int kanan);
void hanoi(int n, char dari, char ke, char bantu, int& langkah);
int cariBiner(const int a[], int kiri, int kanan, int dicari);

int main() {
    const int JUMLAH = 8;
    int terurut[JUMLAH] = {3, 8, 15, 21, 27, 34, 42, 50};

    int pilihan = 0;
    do {
        cout << "\n=== Laboratorium Rekursi ===\n";
        cout << "1. Faktorial dan deret\n";
        cout << "2. Pangkat\n";
        cout << "3. Palindrom\n";
        cout << "4. Menara Hanoi\n";
        cout << "5. Pencarian biner\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 5);

        switch (pilihan) {
            case 1: {
                int n = bacaBulat("n (0 sampai 12)", 0, 12);
                cout << n << "! = " << faktorial(n) << ", 1 + ... + " << n << " = " << jumlahDeret(n) << "\n";
                break;
            }
            case 2: {
                int basis = bacaBulat("Basis (1 sampai 9)", 1, 9);
                int n = bacaBulat("Pangkat (0 sampai 9)", 0, 9);
                cout << basis << "^" << n << " = " << pangkat(basis, n) << "\n";
                break;
            }
            case 3: {
                string kata;
                cout << "Kata (tanpa spasi): ";
                cin >> kata;
                if (palindrom(kata, 0, kata.length() - 1)) {
                    cout << kata << " adalah palindrom\n";
                } else {
                    cout << kata << " bukan palindrom\n";
                }
                break;
            }
            case 4: {
                int n = bacaBulat("Banyak cakram (1 sampai 8)", 1, 8);
                int langkah = 0;
                hanoi(n, 'A', 'C', 'B', langkah);
                cout << "Total " << langkah << " langkah\n";
                break;
            }
            case 5: {
                cout << "Larik terurut: ";
                for (int i = 0; i < JUMLAH; i++) {
                    cout << terurut[i] << " ";
                }
                cout << "\n";
                int dicari = bacaBulat("Angka yang dicari", 0, 99);
                int posisi = cariBiner(terurut, 0, JUMLAH - 1, dicari);
                if (posisi == -1) {
                    cout << dicari << " tidak ada\n";
                } else {
                    cout << dicari << " ada di indeks " << posisi << "\n";
                }
                break;
            }
            default:
                cout << "Sampai jumpa.\n";
        }
    } while (pilihan != 0);
    return 0;
}

int bacaBulat(string label, int bawah, int atas) {
    int n = 0;
    cout << label << ": ";
    cin >> n;
    while (cin.fail() || n < bawah || n > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". " << label << ": ";
        cin >> n;
    }
    return n;
}

// Dua contoh yang sudah jadi: pola base case lalu recursive case.
int faktorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * faktorial(n - 1);
}

int jumlahDeret(int n) {
    if (n == 0) {
        return 0;
    }
    return n + jumlahDeret(n - 1);
}

// TODO 1
int pangkat(int basis, int n) {
    if (n == 0) {
        return 1;
    }

    int hasilnya = pangkat(basis, n - 1);
    return hasilnya * basis;
}

// TODO 2
bool palindrom(string s, int kiri, int kanan) {
    if (kiri >= kanan) {
        return true;
    }

    if (s[kiri] != s[kanan]) {
        return false;
    }

    int awalSelanjutnya = kiri + 1;
    int akhirSelanjutnya = kanan - 1;

    return palindrom(s, awalSelanjutnya, akhirSelanjutnya);
}

// TODO 3
void hanoi(int n, char dari, char ke, char bantu, int& langkah) {
    if (n == 0) {
        return;
    }

    hanoi(n - 1, dari, bantu, ke, langkah);

    langkah = langkah + 1;

    cout << "Langkah " << langkah
         << ": Pindah Cakram " << n
         << " dari " << dari << " ke " << ke << "\n";

    hanoi(n - 1, bantu, ke, dari, langkah);
}

// TODO 4
int cariBiner(const int a[], int kiri, int kanan, int dicari) {
    if (kiri > kanan) {
        return -1;
    }

    int ditengah = (kiri + kanan) / 2;

    if (a[ditengah] == dicari) {
        return ditengah;
    }

    if (dicari < a[ditengah]) {
        return cariBiner(a, kiri, ditengah - 1, dicari);
    }

    return cariBiner(a, ditengah + 1, kanan, dicari);
}