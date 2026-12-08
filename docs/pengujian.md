# Laporan Pengujian Program

## Lingkungan Pengujian
- **Sistem Operasi:** Windows (PowerShell)
- **Compiler:** `gcc.exe (MinGW.org GCC-6.3.0-1) 6.3.0`
- **Perintah Kompilasi:** `gcc -std=c11 -Wall -Wextra -Werror -o krl_app.exe src/main.c`
- **Hasil Kompilasi:** Berhasil (exit code `0`, bebas peringatan dan error).

## Tabel Kasus Uji

| No. | Skenario / Input | Hasil Diharapkan | Hasil Aktual | Status | Catatan |
| :---: | :--- | :--- | :--- | :---: | :--- |
| 1 | **Kondisi belum ada data:** Saat `jumlahKartu == 0`, pilih menu `2` (Tampilkan Daftar Kartu). | Program tidak error dan menampilkan pesan bahwa data masih kosong. | Menampilkan `[!] Data kartu masih kosong.` | Berhasil | Menu 3–7 juga aman menolak saat data kosong. |
| 2 | **Validasi saldo habis (`Rp 0`) & saldo kritis (`< Rp 5000`) saat Catat Perjalanan:** Muat 6 contoh (`8`), lalu pilih `4` untuk kartu `1006` (`Bagas`, saldo `0`) dan `1005` (`Samsudin Sumandi`, saldo `4000`). | Kartu `1006` menampilkan pesan saldo habis; kartu `1005` ditolak karena kurang dari minimal tap-in `Rp 5000`. | Kartu `1006` menampilkan `[!] Saldo habis. Silakan top-up terlebih dahulu.`; kartu `1005` menampilkan `[!] Tap-in ditolak! Saldo kurang dari Rp 5000.` | Berhasil | Pesan saldo `0` dibedakan jelas dari saldo `< 5000`. |
| 3 | **Alur normal & histori pencatatan di Rekap (`5`):** Top-up `1005` sebesar `50000`, catat perjalanan `1001` (`Nadia`) tarif `5000`, catat perjalanan `1002` (`Lucia`) tarif `3000`, lalu pilih menu `5`. | Rekap menampilkan total saldo `Rp 150500`, rata-rata `Rp 25083`, total top-up `Rp 545000`, status (`AMAN=4 \| PERLU TOP-UP=1 \| KRITIS=0 \| HABIS=1`), prioritas top-up, serta list histori bernomor (`Top-Up #1`, `Catat Perjalanan #1`, `Catat Perjalanan #2`). | Seluruh statistik, daftar prioritas (`1008` Dimas dan `1006` Bagas), dan list 3 histori pencatatan tampil tepat dan berurutan. | Berhasil | Histori bertambah tiap top-up & perjalanan berhasil. |
| 4 | **Pengurutan dari urutan awal belum teratur:** Pilih `6` lalu `1` (Urutkan Saldo Terkecil). | Tabel terurut dari saldo terkecil (`1006` Bagas `Rp 0` `HABIS`) hingga terbesar (`1005` Samsudin Sumandi `Rp 54000` `AMAN`). | Urutan tampil: `1006 Bagas (0)`, `1008 Dimas (12000)`, `1004 Deski (19500)`, `1002 Lucia (25000)`, `1001 Nadia (40000)`, `1005 Samsudin Sumandi (54000)`. | Berhasil | Bubble Sort bekerja sesuai kriteria. |
| 5 | **Pencarian data ditemukan (Binary Search):** Pilih `7`, masukkan nomor kartu `1004`. | Data diurutkan berdasarkan ID lebih dulu lalu menemukan `1004` (`Deski`). | Menampilkan `[OK] Kartu ditemukan!` beserta rincian ID `1004`, nama `Deski`, saldo `Rp 19500 (AMAN)`, top-up `Rp 80000`. | Berhasil | Binary Search berjalan setelah pengurutan ID otomatis. |
| 6 | **Pencarian data tidak ditemukan:** Pilih `7`, masukkan nomor kartu `9999`. | Menampilkan pesan kartu tidak ditemukan tanpa mengubah data. | Menampilkan `[!] Kartu tidak ditemukan.` | Berhasil | Tidak terjadi akses indeks di luar batas. |
| 7 | **Validasi input salah, duplikat ID, & kapasitas penuh:** Pilih menu `abc`, menu `99`, tambah ID duplikat `1005`, lalu isi penuh hingga `30/30` kartu dan pilih menu `1` lagi. | Input huruf/angka salah ditolak tanpa infinite loop, ID duplikat ditolak, dan kartu ke-31 ditolak. | `abc` menampilkan `[!] Harap masukkan angka, coba lagi:`, `99` menampilkan `[!] Menu tidak valid, pilih angka 0 sampai 9.`, ID `1005` menampilkan `[!] Nomor kartu sudah dipakai:`, dan kartu ke-31 menampilkan `[!] Kapasitas kartu penuh.` | Berhasil | `scanf("%49s", teksSalah)` aman membersihkan buffer teks. |
