# Pernyataan Penggunaan AI dan Sumber Lain

Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah membahas rancangan fungsi modular bahasa C, menyederhanakan sintaks agar mudah dipahami dan dijelaskan, serta merapikan templat dokumentasi  bagian yang terpengaruh adalah struktur `bacaAngka()`, penyusunan fungsi pada `src/main.c`, dan format dokumen di folder `docs/`; kontribusi saya adalah menentukan topik pencatatan saldo kartu KRL bagi penumpang KRL/komuter beserta batasan masalahnya, mengubah data simulasi dan menyesuaikan pengecekan validasi di `src/main.c`, meminta penyederhanaan sintaks agar sesuai bahasa C dasar, meninjau alur Bubble Sort serta Binary Search, dan menjalankan seluruh pengujian di terminal.

## Ringkasan 3 Interaksi Paling Berpengaruh

1. **Perancangan struktur data dan fitur proyek KRL**
   - **Prompt:** Meminta bantuan membuat proyek C pencatatan & top-up saldo kartu KRL sesuai ketentuan tugas akhir PDF.
   - **Ringkasan Keluaran:** Dihasilkan kerangka `struct KartuKRL` berkapasitas 30 kartu, menu transaksi, rekap saldo, pengurutan, dan pencarian.
   - **Bagian Diterima / Diubah / Ditolak:** Menerima pembagian fitur utama; menyesuaikan aturan minimal tap-in Rp 5.000 serta menu muat data contoh dan reset data.
   - **Cara Memeriksa:** Memeriksa kesesuaian fitur terhadap daftar persyaratan teknis di dokumen tugas.

2. **Penyederhanaan sintaks dan struktur data agar mudah dipahami**
   - **Prompt:** Meminta agar sintaks yang membingungkan (`getchar() != '\n'`, `fgets` + `strcspn`, `keHurufBesar` + `strcmp`, `strstr`) dan data yang terlalu rumit disederhanakan agar mudah dibaca manusia.
   - **Ringkasan Keluaran:** Struktur `KartuKRL` diringkas menjadi 4 field (`id`, `nama`, `saldo`, `totalTopUp`) dengan ID bertipe `int`, algoritma pengurutan memakai Bubble Sort, dan penanganan input huruf cukup memakai `scanf("%49s", teksSalah)` di dalam `bacaAngka()`.
   - **Bagian Diterima / Diubah / Ditolak:** Menerima seluruh penyederhanaan karena jauh lebih ringkas dan mudah dijelaskan saat presentasi.
   - **Cara Memeriksa:** Membaca baris demi baris `src/main.c` dan menguji input huruf `"abc"` pada menu untuk memastikan tidak terjadi error/loop.

3. **Penambahan pengurutan otomatis sebelum Binary Search**
   - **Prompt:** Memastikan Binary Search tetap akurat meski data sebelumnya diurutkan berdasarkan saldo.
   - **Ringkasan Keluaran:** Menambahkan pemanggilan `urutkanKartu(2)` di dalam `cariKartu()` sebelum proses Binary Search berjalan.
   - **Bagian Diterima / Diubah / Ditolak:** Menerima solusi karena langsung menjamin syarat keterurutan Binary Search.
   - **Cara Memeriksa:** Menguji pengurutan berdasarkan saldo terkecil terlebih dahulu, lalu langsung mencari ID `1004` dan memastikan data ditemukan dengan benar.

## Sumber Pustaka / Referensi Lain
- Pustaka standar bahasa C (`<stdio.h>`) — tanpa pustaka tambahan dan tanpa fungsi sorting/searching bawaan.
