# Sistem Pencatatan & Top-Up Saldo Kartu KRL

- **Nama Lengkap:** Fachry Andhika Purnomo
- **Kelas:** MKB 1B
- **Mata Kuliah:** Algoritma dan Pemrograman C
- **Link Video Presentasi:** https://drive.google.com/file/d/1r7RAVsKM56Xub7-cclfTeVqK7K1H-qUm/view


---

## Ringkasan Masalah, Calon Pengguna, Solusi, dan Batasan

- **Masalah:** Penumpang KRL (anak kereta) sering tidak mengetahui bahwa saldonya kurang dari batas minimum (**Rp 5.000**) sebelum *tap-in* di gate stasiun sehingga harus keluar antrean untuk *top-up* darurat dan menyebabkan antrean  panjang. Selain itu, pencatatan transaksi *top-up* dan sisa saldo yang masih manual menyulitkan pemantauan total *top-up*, pengurutan prioritas isi ulang, dan pencarian kartu dengan cepat.
- **Calon Pengguna:** Penumpang KRL / Anak Kereta (atau pengelola kartu di lingkungan kos/komunitas komuter) yang ingin mencatat, memantau saldo kartu, dan mengecek kelayakan *tap-in*.
- **Solusi:** Program terminal berbahasa C sederhana yang mencatat hingga 30 kartu KRL, memproses **top-up saldo** dan **catatan perjalanan (potong saldo)** dengan penolakan otomatis jika saldo habis (`Rp 0`) maupun di bawah batas minimal *tap-in* (`Rp 5.000`), menampilkan **rekap statistik + histori pencatatan transaksi**, serta mendukung **pengurutan (Bubble Sort)** dan **pencarian (Binary Search)**.
- **Batasan:** Berjalan secara luring (*offline*) di terminal tanpa GUI, internet, koneksi perbankan nyata, maupun pembaca kartu fisik (NFC/RFID *card reader*); data disimpan sementara di memori (*array of struct*) selama program berjalan.

---

## Daftar Fitur & Pemetaan Konsep

| Konsep / Fitur | Penjelasan Singkat | Lokasi (`src/main.c`) |
| :--- | :--- | :--- |
| **Array of Struct** | `struct KartuKRL` (`kartu[30]`) dan `struct Histori` (`histori[100]`) | [`L7-L27`](src/main.c#L7-L27) |
| **Input & Validasi Aman** | `bacaAngka()` membaca angka dan membuang teks salah (`%49s`) jika pengguna mengetik huruf | [`L30-L40`](src/main.c#L30-L40) |
| **Tambah & Tampil Data** | Menambah kartu baru (`1000–9999`, cek duplikat & penuh) serta menampilkan tabel kartu | `tambahKartu` ([`L78-L119`](src/main.c#L78-L119)), `tampilkanKartu` ([`L122-L143`](src/main.c#L122-L143)) |
| **Top-Up & Perjalanan** | Tambah saldo (`10000–1000000`) dan potong saldo perjalanan (tolak jika histori penuh, saldo `0`, atau `< 5000`) + simpan histori | `topUpSaldo` ([`L146-L191`](src/main.c#L146-L191)), `catatPerjalanan` ([`L194-L248`](src/main.c#L194-L248)), `simpanHistori` ([`L67-L75`](src/main.c#L67-L75)) |
| **Rekap & Histori Pencatatan** | Hitung total saldo, rata-rata, total top-up, status (`AMAN`, `PERLU TOP-UP`, `KRITIS`, `HABIS`), prioritas top-up, dan daftar histori bernomor | `rekapLaporan` ([`L251-L331`](src/main.c#L251-L331)), `cetakStatus` ([`L43-L53`](src/main.c#L43-L53)) |
| **Sorting (Mandiri)** | **Bubble Sort** berdasarkan saldo terkecil atau nomor ID terkecil | `urutkanKartu` ([`L336-L356`](src/main.c#L336-L356)), `menuUrutkan` ([`L359-L380`](src/main.c#L359-L380)) |
| **Searching (Mandiri)** | **Binary Search** berdasarkan nomor kartu `id` (otomatis urutkan ID lebih dulu) | `cariKartu` ([`L383-L427`](src/main.c#L383-L427)) |
| **Data Contoh & Reset** | Memuat 6 data contoh simulasi atau mengosongkan semua data & histori | `muatDataContoh` ([`L430-L453`](src/main.c#L430-L453)), `resetSemuaData` ([`L456-L461`](src/main.c#L456-L461)) |

---

## Compiler, Kompilasi, dan Cara Menjalankan

- **Lingkungan Pengujian:** Windows (PowerShell), `gcc.exe (MinGW.org GCC-6.3.0-1) 6.3.0`
- **Perintah Kompilasi:**
  ```bash
  gcc -std=c11 -Wall -Wextra -o krl_app src/main.c
  ```
- **Cara Menjalankan:**
  - Windows: `.\krl_app.exe`
  - Linux/macOS: `./krl_app`
  *(Jangan unggah file `.exe` ke GitHub).*

### Contoh Penggunaan Singkat
1. Pilih menu `8` untuk memuat 6 data contoh simulasi (`1005` s.d. `1004`), atau pilih `1` untuk menambah kartu baru secara manual.
2. Pilih menu `2` untuk melihat daftar kartu beserta status saldonya (`AMAN`, `PERLU TOP-UP`, `KRITIS`, `HABIS`).
3. Pilih menu `3` untuk *top-up* saldo (misal ID `1005` sebesar `50000`), atau menu `4` untuk mencatat perjalanan KRL.
4. Pilih menu `5` untuk melihat rekap statistik saldo, kartu prioritas *top-up*, dan list histori transaksi bernomor.
5. Pilih menu `6` untuk mengurutkan data (Bubble Sort) dan menu `7` untuk mencari kartu berdasarkan ID (Binary Search).

---

## Tautan Dokumentasi Repositori

- [Usulan Masalah (`docs/usulan-masalah.md`)](docs/usulan-masalah.md)
- [Rancangan Program (`docs/rancangan.md`)](docs/rancangan.md)
- [Laporan Akhir (`docs/laporan.md`)](docs/laporan.md)
- [Laporan Pengujian (`docs/pengujian.md`)](docs/pengujian.md)
- [Catatan Proses (`docs/catatan-proses.md`)](docs/catatan-proses.md)
- [Pernyataan Penggunaan AI (`docs/penggunaan-ai.md`)](docs/penggunaan-ai.md)
- [Referensi Data Contoh (`data/contoh-data.txt`)](data/contoh-data.txt)

---

## Keterbatasan & Sumber Pustaka
- **Keterbatasan:** Penyimpanan bersifat sementara di memori (*array of struct*) tanpa penyimpanan file permanen, tanpa koneksi bank nyata, dan tanpa pemindai NFC/RFID fisik.
- **Sumber Pustaka:** Memakai pustaka standar bahasa C (`<stdio.h>`) tanpa fungsi `qsort` atau `bsearch` bawaan.