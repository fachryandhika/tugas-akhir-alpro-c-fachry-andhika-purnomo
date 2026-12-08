# Usulan Masalah: Sistem Pencatatan & Top-Up Saldo Kartu KRL

## 1. Masalah 
- Penumpang KRL atau Anak kereta sering tidak mengetahui bahwa saldonya kurang dari minimum (**Rp 5.000**)  sebelum *tap-in* di gate, sehingga harus terburu-buru ke loket dan menyebabkan antrean panjang.
- Pencatatan transaksi top-up dan sisa saldo masih dilakukan manual di catatan kertas atau di aplikasi handphone, sehingga sulit melihat total top-up, mengurutkan prioritas kartu yang harus diisi ulang, atau mencari kartu tertentu dengan cepat.
## 2. Konteks dan Calon Pengguna
- **Konteks:** Aktivitas komuter harian penumpang KRL (anak kereta) dalam mengelola saldo kartu, pengisian ulang saldo (*top-up*), serta pemantauan kelayakan saldo aman (minimal Rp5.000) sebelum *tap-in* di gate stasiun. 
- **Calon Pengguna:** Penumpang KRL / Anak Kereta (atau pengelola kartu di lingkungan kos/komunitas komuter) yang ingin mencatat, memantau saldo kartu, dan mengecek kelayakan *tap-in*.

## 3. Bukti Tahap *Empathize*
- Saat saya melihat pada antrean loket stasiun KRL dan area tempat tinggal komuter, ditemukan bahwa beberapa pengguna KRL harian pernah tertahan di *gate tap-in* karena lupa menyisakan saldo aman minimum (Rp5.000). Hal ini memaksa mereka keluar dari antrean *gate* untuk melakukan *top-up* darurat, yang akhirnya menghambat waktu perjalanan.
## 4. Solusi dan Manfaat Program
- Membantu penumpang KRL mencatat data kartu (ID kartu, nama pemilik, saldo, total top-up, dan status kelayakan) di terminal C.
- Menyediakan fitur *top-up* saldo dan simulasi pemotongan saldo perjalanan dengan peringatan otomatis jika saldo habis (`Rp 0`) maupun kurang dari **Rp 5.000**.
- Menampilkan rekapitulasi data seperti total saldo, rata-rata saldo, daftar kartu yang perlu diisi ulang (`< Rp 15.000`), serta daftar histori transaksi.

## 5. Batasan Masalah
- Program berjalan secara luring (*offline*) di terminal C tanpa GUI, internet, atau koneksi bank nyata.
- Data disimpan sementara di memori program (*array of struct*) saat program dijalankan saja. 
- Tidak terhubung langsung dengan alat pemindai fisik (NFC/RFID *card reader*).

## 6. Rencana Struktur Data, Sorting, dan Searching
- **Rencana Data:** Array of `struct KartuKRL` berkapasitas **30 data** (memenuhi minimal 20 data) dengan 4 atribut sederhana (`id`, `nama`, `saldo`, `totalTopUp`) dan **6 data contoh simulasi**.
- **Rencana Sorting:** Implementasi mandiri **Bubble Sort** untuk mengurutkan kartu berdasarkan saldo terkecil (prioritas top-up) maupun nomor ID terkecil.
- **Rencana Searching:** Implementasi mandiri **Binary Search** untuk mencari nomor kartu (`id`), dengan mengurutkan data berdasarkan `id` terlebih dahulu sebelum pencarian.
