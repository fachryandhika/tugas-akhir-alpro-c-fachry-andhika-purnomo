# Rancangan Program: Pencatatan & Top-Up Saldo Kartu KRL

## 1. Rancangan Struktur Data (`struct`)
Program memakai dua `struct` sederhana: `KartuKRL` (kapasitas `MAX_KARTU = 30`) untuk menyimpan data kartu, dan `Histori` (kapasitas `MAX_HISTORI = 100`) untuk mencatat riwayat transaksi top-up dan perjalanan.

```c
struct KartuKRL {
    int id;          // Nomor kartu 4 digit (contoh: 1005)
    char nama[30];   // Nama pemilik kartu
    int saldo;       // Saldo saat ini (Rp)
    int totalTopUp;  // Akumulasi nominal top-up (Rp)
};

struct Histori {
    int idKartu;     // Nomor kartu yang bertransaksi
    int tipe;        // 1 = Top-Up, 2 = Catat Perjalanan
    int nominal;     // Nominal transaksi (Rp)
    int saldoAkhir;  // Sisa saldo setelah transaksi (Rp)
};
```

Status saldo ditentukan fungsi `cetakStatus(int saldo)`:
- `HABIS`: `saldo == 0`
- `KRITIS`: `0 < saldo < 5000`
- `PERLU TOP-UP`: `5000 <= saldo < 15000`
- `AMAN`: `saldo >= 15000`

## 2. Alur Program (Pseudocode)

### Pseudocode Menu Utama (`main`)
```text
MULAI
  jumlahKartu <- 0
  jumlahHistori <- 0

  ULANGI
    TAMPILKAN menu utama (0 - 9)
    pilihan <- bacaAngka()

    JIKA pilihan == 1 -> PANGGIL tambahKartu()
    JIKA pilihan == 2 -> PANGGIL tampilkanKartu()
    JIKA pilihan == 3 -> PANGGIL topUpSaldo()
    JIKA pilihan == 4 -> PANGGIL catatPerjalanan()
    JIKA pilihan == 5 -> PANGGIL rekapLaporan()
    JIKA pilihan == 6 -> PANGGIL menuUrutkan()
    JIKA pilihan == 7 -> PANGGIL cariKartu()
    JIKA pilihan == 8 -> PANGGIL muatDataContoh()
    JIKA pilihan == 9 -> PANGGIL resetSemuaData()
    JIKA pilihan == 0 -> TAMPILKAN "Program selesai. Terima kasih!"
    LAINNYA           -> TAMPILKAN "Menu tidak valid"
  SELAMA pilihan != 0
SELESAI
```

### Pseudocode Validasi & Pencatatan Perjalanan (`catatPerjalanan`)
```text
JIKA jumlahKartu == 0 -> TAMPILKAN "Data kartu masih kosong", KEMBALI
JIKA jumlahHistori >= MAX_HISTORI -> TAMPILKAN "Histori penuh", KEMBALI
BACA idCari melalui bacaAngka()
pos <- cariPosisiId(idCari)
JIKA pos == -1 -> TAMPILKAN "Kartu tidak ditemukan", KEMBALI

JIKA kartu[pos].saldo == 0:
    TAMPILKAN "[!] Saldo habis. Silakan top-up terlebih dahulu."
    KEMBALI
JIKA kartu[pos].saldo < 5000:
    TAMPILKAN "[!] Tap-in ditolak! Saldo kurang dari Rp 5000."
    KEMBALI

BACA tarif (3000 - 15000, tidak melebihi saldo)
kartu[pos].saldo <- kartu[pos].saldo - tarif
PANGGIL simpanHistori(kartu[pos].id, 2, tarif, kartu[pos].saldo)
```

### Pseudocode Pengurutan Bubble Sort (`urutkanKartu`)
```text
UNTUK i <- 0 SAMPAI jumlahKartu - 2:
    UNTUK j <- 0 SAMPAI jumlahKartu - 2 - i:
        JIKA mode == 1 DAN kartu[j].saldo > kartu[j + 1].saldo:
            TUKAR kartu[j] dengan kartu[j + 1]
        JIKA mode == 2 DAN kartu[j].id > kartu[j + 1].id:
            TUKAR kartu[j] dengan kartu[j + 1]
```

### Pseudocode Pencarian Binary Search (`cariKartu`)
```text
JIKA jumlahKartu == 0 -> TAMPILKAN "Data kartu masih kosong", KEMBALI
BACA idCari melalui bacaAngka()
PANGGIL urutkanKartu(2)   // Urutkan ID dari terkecil lebih dulu

kiri <- 0
kanan <- jumlahKartu - 1
ketemu <- -1

SELAMA kiri <= kanan:
    tengah <- (kiri + kanan) / 2
    JIKA kartu[tengah].id == idCari -> ketemu <- tengah, BERHENTI
    JIKA kartu[tengah].id < idCari  -> kiri <- tengah + 1
    LAINNYA                         -> kanan <- tengah - 1

JIKA ketemu != -1 -> TAMPILKAN detail kartu[ketemu]
LAINNYA           -> TAMPILKAN "[!] Kartu tidak ditemukan."
```

## 3. Daftar Fungsi dan Tanggung Jawab
Semua fungsi ada di [src/main.c](file:///c:/Users/fachr/Downloads/Algoritma%20Pemograman/Tugas%20akhir%20alpro/src/main.c):

| Fungsi | Tugas Utama |
| :--- | :--- |
| `bacaAngka` | Membaca angka bulat dan membuang teks salah jika pengguna mengetik huruf. |
| `cetakStatus` | Menampilkan status `HABIS`, `KRITIS`, `PERLU TOP-UP`, atau `AMAN` sesuai saldo. |
| `cariPosisiId` | Mencari indeks kartu berdasarkan ID (dipakai saat cek duplikat, top-up, dan perjalanan). |
| `simpanHistori` | Menyimpan catatan transaksi Top-Up (`tipe = 1`) atau Catat Perjalanan (`tipe = 2`) ke array `histori[]`. |
| `tampilkanKartu` | Menampilkan seluruh data kartu dalam tabel rapi atau pesan jika masih kosong. |
| `tambahKartu` | Menambah kartu baru setelah cek kapasitas penuh, rentang ID `1000–9999`, duplikat ID, dan saldo awal `0–2000000`. |
| `topUpSaldo` | Menambah saldo (`10000–1000000`, maks saldo `2000000`) dan mencatat ke histori. |
| `catatPerjalanan` | Menolak jika saldo `0` atau `< 5000`, memotong saldo sesuai tarif (`3000–15000`), dan mencatat ke histori. |
| `rekapLaporan` | Menghitung total saldo, rata-rata, total top-up, sebaran status, prioritas top-up, serta daftar histori bernomor. |
| `urutkanKartu`, `menuUrutkan` | Mengurutkan data memakai Bubble Sort (berdasarkan saldo terkecil atau ID terkecil). |
| `cariKartu` | Mengurutkan ID terlebih dahulu lalu mencari kartu memakai Binary Search. |
| `muatDataContoh`, `resetSemuaData` | Memuat 6 data contoh simulasi yang urutannya belum teratur atau mengosongkan semua data. |

## 4. Kendala dan Upaya Perbaikan
- **Kendala:** Pada versi sebelumnya, ketika saldo kartu bernilai `Rp 0`, pesan penolakan di `catatPerjalanan` masih sama dengan saldo `< Rp 5000` dan rekap belum menampilkan daftar riwayat pencatatan transaksi.
- **Perbaikan:** Memisahkan pengecekan `saldo == 0` sebelum `saldo < 5000` dengan pesan `[!] Saldo habis. Silakan top-up terlebih dahulu.`, menambahkan validasi kapasitas histori penuh (`jumlahHistori >= MAX_HISTORI`) serta pengecekan `pos == -1` di `rekapLaporan()`, dan menambahkan `struct Histori` + `simpanHistori()` agar seluruh transaksi tampil sebagai list bernomor.
