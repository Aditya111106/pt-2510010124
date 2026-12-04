# Rancangan Top-Down: Sistem Pengelolaan Kas Kelas

## Identitas
- Nama: Aditya Hendy Novian
- NPM: 2510010124
- Pertemuan: 11
- Judul program: Sistem Pengelolaan Kas Kelas

## 1. Masalah dan Pengguna
Program Sistem Pengelolaan Kas Kelas dibuat untuk membantu bendahara kelas mencatat pembayaran iuran mingguan dari 30 siswa. Setiap siswa membayar Rp5.000 setiap minggu. Program dapat menampilkan daftar siswa, mencatat pembayaran beserta tanggalnya, menampilkan siswa yang belum membayar, dan menghitung total kas yang terkumpul. Status pembayaran mengikuti minggu berjalan dan diperbarui menjadi belum membayar ketika minggu baru dimulai. Program selesai ketika bendahara memilih menu keluar.

## 2. Data yang Disimpan

| Larik/variabel | Tipe | Isi | Berubah? |
|---|---|---|---|
| `nama` | `string[30]` | Nama 30 siswa | Tidak |
| `sudah_bayar` | `bool[30]` | Status pembayaran minggu berjalan | Ya |
| `tanggal` | `string[30]` | Tanggal pembayaran terakhir | Ya |
| `minggu_bayar` | `string[30]` | Identitas minggu saat siswa membayar | Ya |
| `jumlah_siswa` | `const int` | Jumlah siswa, yaitu 30 | Tidak |
| `pilihan` | `int` | Pilihan menu pengguna | Ya |

Nominal iuran mingguan adalah Rp5.000. Target kas jika seluruh siswa membayar adalah 30 × Rp5.000 = Rp150.000.

Larik `minggu_bayar` digunakan untuk mengetahui apakah pembayaran siswa tercatat pada minggu yang sedang berjalan. Minggu dimulai pada hari Senin. Data program ini disimpan di memori selama program berjalan; belum menggunakan penyimpanan berkas permanen.

## 3. Bagan Hierarki

```text
main
├── bacaBulat
├── tampilkanDaftar
├── catatPembayaran
│   ├── kunciMingguIni
│   ├── bacaBulat
│   └── tanggalHariIni
├── tampilkanBelumBayar
└── tampilkanRekap
    └── hitungTotalKas
```

Catatan: `kunciMingguIni` juga dipakai oleh `main` untuk menentukan minggu berjalan. Fungsi yang dipanggil dari lebih dari satu tempat dapat ditampilkan kembali pada bagan sesuai aturan modul.

## 4. Tabel Fungsi

| Fungsi | Tugas (satu kalimat) | Parameter (const?) | Kembalian | Tahap |
|---|---|---|---|---|
| `bacaBulat` | Membaca bilangan bulat yang berada dalam rentang yang ditentukan. | Pesan `const string&`, batas bawah dan atas | `int` | 2 |
| `tanggalHariIni` | Mengambil tanggal komputer saat ini. | Tidak ada | `string` | 2 |
| `kunciMingguIni` | Menghasilkan identitas minggu berjalan dengan Senin sebagai awal minggu. | Tidak ada | `string` | 2 |
| `tampilkanDaftar` | Menampilkan nama dan status pembayaran seluruh siswa. | Larik nama, status, dan tanggal `const` | `void` | 2 |
| `catatPembayaran` | Mencatat pembayaran seorang siswa dan memperbarui status serta tanggalnya. | Nama `const`; status, tanggal, dan minggu dapat diubah | `void` | 3 |
| `tampilkanBelumBayar` | Menampilkan siswa yang belum membayar pada minggu berjalan. | Larik nama dan status `const` | `void` | 3 |
| `hitungTotalKas` | Menghitung total kas dari siswa yang sudah membayar. | Larik status `const` | `int` | 3 |
| `tampilkanRekap` | Menampilkan jumlah siswa yang sudah dan belum membayar serta total kas. | Larik data `const` | `void` | 4 |

## 5. Rencana Tahap

| Tahap | Fungsi yang dirinci | Yang sudah bisa dicoba |
|---|---|---|
| 1 | `main` dan semua stub | Menu tampil dan setiap pilihan memanggil stub fungsi. |
| 2 | `bacaBulat`, `tanggalHariIni`, `kunciMingguIni`, `tampilkanDaftar` | Input menu tervalidasi dan daftar siswa tampil. |
| 3 | `catatPembayaran`, `tampilkanBelumBayar`, `hitungTotalKas` | Pembayaran dapat dicatat, daftar belum bayar dan total kas dapat dihitung. |
| 4 | `tampilkanRekap` dan pemeriksaan integrasi | Rekap akhir dapat ditampilkan dan semua menu diuji. |

## 6. Uji yang Direncanakan

| No. | Kondisi pengujian | Hasil yang diharapkan |
|---|---|---|
| 1 | Memilih siswa nomor 1 dan mencatat pembayaran. | Status siswa berubah menjadi sudah bayar, tanggal tercatat, dan total bertambah Rp5.000. |
| 2 | Memasukkan huruf saat program meminta nomor menu. | Program menolak input dan meminta bilangan bulat kembali. |
| 3 | Memasukkan nomor siswa 0 atau 31. | Program menolak nomor di luar rentang 1–30. |
| 4 | Mencatat pembayaran untuk siswa yang sama dua kali pada minggu yang sama. | Pembayaran kedua ditolak agar tidak terjadi pembayaran ganda. |
| 5 | Memeriksa rekap setelah 30 siswa membayar. | Total kas menunjukkan Rp150.000 dan semua siswa berstatus sudah membayar. |
| 6 | Memulai minggu baru. | Status pembayaran minggu sebelumnya tidak dihitung sebagai pembayaran minggu baru. |

## Catatan implementasi
- Program menggunakan larik sejajar dan kapasitas tetap 30 siswa.
- Tidak ada variabel global untuk data siswa.
- Parameter larik yang hanya dibaca menggunakan `const`.
- Input bilangan menggunakan `cin.fail` melalui `cin` dalam fungsi `bacaBulat`, `clear`, dan `ignore`.
- Program menggunakan C++20.
- Data belum disimpan ke file, sehingga data pembayaran akan hilang ketika program ditutup.
