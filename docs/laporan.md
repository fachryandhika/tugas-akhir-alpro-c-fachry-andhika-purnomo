# Laporan Akhir Proyek: Pencatatan & Top-Up Saldo Kartu KRL

## 1. Analisis Masalah & Bukti *Empathize*
Penumpang KRL (anak kereta) memerlukan saldo minimal **Rp 5.000** agar dapat melakukan *tap-in* di gate stasiun. Dalam keseharian, pencatatan sisa saldo dan transaksi *top-up* masih sering dilakukan secara manual di catatan kertas atau aplikasi ponsel, sehingga penumpang sulit memantau kartu yang saldonya menipis atau habis, melihat total *top-up*, mengurutkan prioritas isi ulang, dan mencari data kartu tertentu dengan cepat.

**Bukti Tahap *Empathize*:** Berdasarkan pengamatan pada antrean loket stasiun KRL dan area tempat tinggal komuter, beberapa pengguna KRL harian pernah tertahan di *gate tap-in* karena lupa menyisakan saldo aman minimum (Rp 5.000). Akibatnya, penumpang harus keluar dari antrean *gate* untuk melakukan *top-up* darurat di loket sehingga menghambat waktu perjalanan dan memicu antrean panjang.

## 2. Solusi dan Batasan
### Solusi
Program berbasis terminal berbahasa C pada [src/main.c] mengelola hingga **30 data kartu KRL** dan **100 histori transaksi** dalam memori, dengan fitur:
- **Pencatatan Kartu Baru (`tambahKartu`):** Memvalidasi kapasitas penuh (`MAX_KARTU = 30`), rentang ID (`1000–9999`), keunikan nomor kartu, serta saldo awal (`0–2.000.000`).
- **Simulasi *Top-Up* Saldo (`topUpSaldo`):** Memvalidasi rentang *top-up* (`10.000–1.000.000`), batas saldo maksimal (`2.000.000`), dan kapasitas histori (`MAX_HISTORI = 100`), lalu mencatat ke histori.
- **Pencatatan Perjalanan (`catatPerjalanan`):** Memberikan penolakan khusus bila saldo habis (`0`) maupun bila saldo di bawah batas minimal *tap-in* (`< 5.000`), memotong saldo sesuai tarif (`3.000–15.000`), dan menyimpan ke histori.
- **Rekap Laporan & Histori (`rekapLaporan`):** Menghitung total saldo, rata-rata saldo, total *top-up*, sebaran status (`AMAN`, `PERLU TOP-UP`, `KRITIS`, `HABIS`), daftar prioritas *top-up* (`< Rp 15.000`), serta daftar bernomor histori *top-up* dan perjalanan (`Top-Up #1`, `Catat Perjalanan #1`, dst.) dengan penjagaan `pos == -1`.
- **Sorting & Searching:** Mengurutkan kartu dengan **Bubble Sort** dan mencari kartu berdasarkan ID dengan **Binary Search**.

### Batasan
- Berjalan secara luring (*offline*) di terminal C tanpa GUI, internet, atau koneksi perbankan nyata.
- Data kartu dan histori disimpan sementara di memori (*array of struct*) selama program berjalan tanpa basis data atau berkas permanen.
- Tidak terhubung langsung dengan perangkat pembaca kartu fisik (NFC/RFID *card reader*).

## 3. Rancangan Data, Algoritma, dan Pembagian Fungsi
### Rancangan Data (`struct`)
1. `struct KartuKRL` pada array `kartu[30]`: menyimpan `id`, `nama`, `saldo`, dan `totalTopUp`.
2. `struct Histori` pada array `histori[100]`: menyimpan `idKartu`, `tipe` (`1 = Top-Up`, `2 = Perjalanan`), `nominal`, dan `saldoAkhir`.

### Algoritma Program Utama
1. Program dimulai dengan `jumlahKartu = 0` dan `jumlahHistori = 0`, lalu menjalankan perulangan `do-while` untuk menampilkan menu `0–9` dan membaca pilihan melalui `bacaAngka()` (yang membuang input non-angka lewat `scanf("%49s", teksSalah)` agar tidak terjadi *infinite loop*).
2. Pengguna dapat memuat 6 data contoh (`muatDataContoh`) atau menambah data sendiri (`tambahKartu`), melakukan transaksi *top-up*/perjalanan, melihat rekap & histori, mengurutkan data, mencari kartu, atau mereset data (`resetSemuaData`) hingga memilih `0` (Keluar).

### Pembagian Fungsi di Luar `main()`
- **Fungsi Bantu & Validasi:** `bacaAngka`, `cetakStatus`, `cariPosisiId`, `simpanHistori`.
- **Pengelolaan Data & Transaksi:** `tambahKartu`, `tampilkanKartu`, `topUpSaldo`, `catatPerjalanan`, `muatDataContoh`, `resetSemuaData`.
- **Pengolahan Data & Histori:** `rekapLaporan`.
- **Algoritma Sorting & Searching:** `urutkanKartu`, `menuUrutkan`, `cariKartu`.

## 4. Penjelasan Pemilihan Algoritma Sorting & Searching
- **Sorting — Bubble Sort (`urutkanKartu`):** Dipilih karena logikanya paling sederhana dan mudah ditelusuri dengan membandingkan dua data  dan menukarnya jika urutan belum sesuai. Dengan kapasitas maksimal 30 data, berjalan sangat cepat secara *in-place*. Program menyediakan 2 mode pengurutan: berdasarkan saldo terkecil (`mode == 1`) untuk prioritas *top-up*, dan berdasarkan ID terkecil (`mode == 2`).
- **Searching — Binary Search (`cariKartu`):** Dipilih untuk mencari nomor kartu (`id`) secara efisien dengan cara membagi kumpulan data menjadi dua bagian secara berulang hingga data yang dicari ditemukan. Sesuai syarat Binary Search, fungsi `cariKartu()` memanggil `urutkanKartu(2)` terlebih dahulu agar array terurut berdasarkan `id` sebelum pencarian dilakukan.

## 5. Ringkasan Pengujian
Program dikompilasi menggunakan `gcc -std=c11 -Wall -Wextra -Werror` tanpa peringatan maupun galat, dan seluruh 7 kasus uji pada [pengujian.md] telah dijalankan serta berstatus **Berhasil**.
