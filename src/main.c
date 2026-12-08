#include <stdio.h>

#define MAX_KARTU 30
#define MAX_HISTORI 100

// Data setiap kartu KRL
struct KartuKRL {
    int id;
    char nama[30];
    int saldo;
    int totalTopUp;
};

// Data histori transaksi Perjalanan
struct Histori {
    int idKartu;
    int tipe;       // 1 = Top-Up, 2 = Perjalanan
    int nominal;
    int saldoAkhir;
};

// Penyimpanan data utama program
struct KartuKRL kartu[MAX_KARTU];
int jumlahKartu = 0;
struct Histori histori[MAX_HISTORI];
int jumlahHistori = 0;

// Membaca input angka
int bacaAngka() {
    int angka;
    char teksSalah[50];

    while (scanf("%d", &angka) != 1) {
        scanf("%49s", teksSalah);
        printf("[!] Harap masukkan angka, coba lagi: ");
    }

    return angka;
}

// Menampilkan status saldo
void cetakStatus(int saldo) {
    if (saldo == 0) {
        printf("HABIS");
    } else if (saldo < 5000) {
        printf("KRITIS");
    } else if (saldo < 15000) {
        printf("PERLU TOP-UP");
    } else {
        printf("AMAN");
    }
}

// Mencari kartu berdasarkan ID
int cariPosisiId(int idCari) {
    for (int i = 0; i < jumlahKartu; i++) {
        if (kartu[i].id == idCari) {
            return i;
        }
    }

    return -1;
}

// Menyimpan histori transaksi
void simpanHistori(int idKartu, int tipe, int nominal, int saldoAkhir) {
    if (jumlahHistori < MAX_HISTORI) {
        histori[jumlahHistori].idKartu = idKartu;
        histori[jumlahHistori].tipe = tipe;
        histori[jumlahHistori].nominal = nominal;
        histori[jumlahHistori].saldoAkhir = saldoAkhir;
        jumlahHistori++;
    }
}

// 1. Tambah kartu baru
void tambahKartu() {
    struct KartuKRL baru;

    if (jumlahKartu >= MAX_KARTU) {
        printf("\n[!] Kapasitas kartu penuh.\n");
        return;
    }

    printf("\n--- Tambah Kartu KRL Baru ---\n");
    printf("Masukkan Nomor Kartu (1000 - 9999): ");
    baru.id = bacaAngka();

    while (baru.id < 1000 || baru.id > 9999 ||
           cariPosisiId(baru.id) != -1) {

        if (baru.id < 1000 || baru.id > 9999) {
            printf("[!] Nomor kartu harus 1000 - 9999: ");
        } else {
            printf("[!] Nomor kartu sudah dipakai: ");
        }

        baru.id = bacaAngka();
    }

    printf("Masukkan Nama Pemilik: ");
    scanf(" %29[^\n]", baru.nama);

    printf("Masukkan Saldo Awal (0 - 2000000): ");
    baru.saldo = bacaAngka();

    while (baru.saldo < 0 || baru.saldo > 2000000) {
        printf("[!] Saldo harus 0 sampai 2000000: ");
        baru.saldo = bacaAngka();
    }

    baru.totalTopUp = 0;

    kartu[jumlahKartu] = baru;
    jumlahKartu++;

    printf("[OK] Kartu berhasil ditambahkan!\n");
}

// 2. Tampilkan semua kartu
void tampilkanKartu() {
    if (jumlahKartu == 0) {
        printf("\n[!] Data kartu masih kosong.\n");
        return;
    }

    printf("\n-----------------------------------------------------------------\n");
    printf("No  | ID   | Nama Pemilik         | Saldo      | Top-Up     | Status\n");
    printf("-----------------------------------------------------------------\n");

    for (int i = 0; i < jumlahKartu; i++) {
        printf("%-3d | %-4d | %-20s | Rp %-7d | Rp %-7d | ",
               i + 1, kartu[i].id, kartu[i].nama,
               kartu[i].saldo, kartu[i].totalTopUp);

        cetakStatus(kartu[i].saldo);
        printf("\n");
    }

    printf("-----------------------------------------------------------------\n");
    printf("Total data: %d / %d kartu\n", jumlahKartu, MAX_KARTU);
}

// 3. Top-Up saldo
void topUpSaldo() {
    if (jumlahKartu == 0) {
        printf("\n[!] Data kartu masih kosong.\n");
        return;
    }

    if (jumlahHistori >= MAX_HISTORI) {
        printf("\n[!] Histori sudah penuh. Transaksi tidak bisa dilakukan.\n");
        return;
    }

    printf("\n--- Top-Up Saldo Kartu KRL ---\n");
    printf("Masukkan Nomor Kartu: ");

    int idCari = bacaAngka();
    int pos = cariPosisiId(idCari);

    if (pos == -1) {
        printf("[!] Kartu tidak ditemukan.\n");
        return;
    }

    printf("Pemilik: %s | Saldo sekarang: Rp %d\n",
           kartu[pos].nama, kartu[pos].saldo);

    printf("Masukkan nominal top-up (10000 - 1000000): ");
    int nominal = bacaAngka();

    while (nominal < 10000 || nominal > 1000000 ||
           nominal > 2000000 - kartu[pos].saldo) {

        printf("[!] Nominal tidak valid atau saldo melebihi batas: ");
        nominal = bacaAngka();
    }

    kartu[pos].saldo += nominal;
    kartu[pos].totalTopUp += nominal;

    simpanHistori(kartu[pos].id, 1, nominal, kartu[pos].saldo);

    printf("[OK] Top-up berhasil! Saldo %s sekarang Rp %d (",
           kartu[pos].nama, kartu[pos].saldo);

    cetakStatus(kartu[pos].saldo);
    printf(")\n");
}

// 4. Catat perjalanan KRL
void catatPerjalanan() {
    if (jumlahKartu == 0) {
        printf("\n[!] Data kartu masih kosong.\n");
        return;
    }

    if (jumlahHistori >= MAX_HISTORI) {
        printf("\n[!] Histori sudah penuh. Perjalanan tidak bisa dicatat.\n");
        return;
    }

    printf("\n--- Catat Perjalanan KRL ---\n");
    printf("Masukkan Nomor Kartu: ");

    int idCari = bacaAngka();
    int pos = cariPosisiId(idCari);

    if (pos == -1) {
        printf("[!] Kartu tidak ditemukan.\n");
        return;
    }

    if (kartu[pos].saldo == 0) {
        printf("[!] Saldo habis. Silakan top-up terlebih dahulu.\n");
        return;
    }

    if (kartu[pos].saldo < 5000) {
        printf("[!] Tap-in ditolak! Saldo kurang dari Rp 5000.\n");
        return;
    }

    printf("Saldo %s: Rp %d\n",
           kartu[pos].nama, kartu[pos].saldo);

    printf("Masukkan tarif KRL (3000 - 15000): ");
    int tarif = bacaAngka();

    while (tarif < 3000 || tarif > 15000 ||
           tarif > kartu[pos].saldo) {

        printf("[!] Tarif tidak valid atau melebihi saldo: ");
        tarif = bacaAngka();
    }

    kartu[pos].saldo -= tarif;

    simpanHistori(kartu[pos].id, 2, tarif, kartu[pos].saldo);

    printf("[OK] Perjalanan tercatat! Sisa saldo: Rp %d (",
           kartu[pos].saldo);

    cetakStatus(kartu[pos].saldo);
    printf(")\n");
}

// 5. Rekap laporan dan histori
void rekapLaporan() {
    if (jumlahKartu == 0) {
        printf("\n[!] Data kartu masih kosong.\n");
        return;
    }

    int totalSaldo = 0, totalTopUp = 0;
    int aman = 0, perlu = 0, kritis = 0, habis = 0;

    for (int i = 0; i < jumlahKartu; i++) {
        totalSaldo += kartu[i].saldo;
        totalTopUp += kartu[i].totalTopUp;

        if (kartu[i].saldo == 0) {
            habis++;
        } else if (kartu[i].saldo < 5000) {
            kritis++;
        } else if (kartu[i].saldo < 15000) {
            perlu++;
        } else {
            aman++;
        }
    }

    printf("\n================ REKAP SALDO KARTU KRL ================\n");
    printf("Jumlah Kartu    : %d\n", jumlahKartu);
    printf("Total Saldo     : Rp %d\n", totalSaldo);
    printf("Rata-rata Saldo : Rp %d\n", totalSaldo / jumlahKartu);
    printf("Total Top-Up    : Rp %d\n", totalTopUp);

    printf("Status Kartu    : AMAN=%d | PERLU TOP-UP=%d | KRITIS=%d | HABIS=%d\n",
           aman, perlu, kritis, habis);

    printf("\nDaftar Kartu Perlu Segera Top-Up (< Rp 15000):\n");

    for (int i = 0; i < jumlahKartu; i++) {
        if (kartu[i].saldo < 15000) {
            printf(" - [%d] %-20s : Rp %-7d (",
                   kartu[i].id, kartu[i].nama, kartu[i].saldo);

            cetakStatus(kartu[i].saldo);
            printf(")\n");
        }
    }

    printf("\nHistori Pencatatan (Top-Up & Perjalanan):\n");

    if (jumlahHistori == 0) {
        printf(" (Belum ada histori pencatatan)\n");
    } else {
        int noTopUp = 0, noJalan = 0;

        for (int i = 0; i < jumlahHistori; i++) {
            int pos = cariPosisiId(histori[i].idKartu);

            // Pengecekan posisi kartu
            if (pos == -1) {
                printf(" %d. Kartu tidak ditemukan.\n", i + 1);
                continue;
            }

            if (histori[i].tipe == 1) {
                noTopUp++;

                printf(" %d. Top-Up #%d | [%d] %-16s : +Rp %-7d -> Saldo: Rp %d\n",
                       i + 1, noTopUp, histori[i].idKartu,
                       kartu[pos].nama, histori[i].nominal,
                       histori[i].saldoAkhir);
            } else {
                noJalan++;

                printf(" %d. Catat Perjalanan #%d | [%d] %-16s : -Rp %-7d -> Saldo: Rp %d\n",
                       i + 1, noJalan, histori[i].idKartu,
                       kartu[pos].nama, histori[i].nominal,
                       histori[i].saldoAkhir);
            }
        }
    }

    printf("=======================================================\n");
}

// Bubble Sort
// Mode 1 = saldo terkecil
// Mode 2 = ID terkecil
void urutkanKartu(int mode) {
    for (int i = 0; i < jumlahKartu - 1; i++) {
        for (int j = 0; j < jumlahKartu - 1 - i; j++) {
            int tukar = 0;

            if (mode == 1 && kartu[j].saldo > kartu[j + 1].saldo) {
                tukar = 1;
            }

            if (mode == 2 && kartu[j].id > kartu[j + 1].id) {
                tukar = 1;
            }

            if (tukar == 1) {
                struct KartuKRL sementara = kartu[j];
                kartu[j] = kartu[j + 1];
                kartu[j + 1] = sementara;
            }
        }
    }
}

// 6. Menu urutkan data
void menuUrutkan() {
    if (jumlahKartu == 0) {
        printf("\n[!] Data kartu masih kosong.\n");
        return;
    }

    printf("\n1. Urutkan Saldo Terkecil\n");
    printf("2. Urutkan ID Terkecil\n");
    printf("Pilih (1-2): ");

    int mode = bacaAngka();

    while (mode < 1 || mode > 2) {
        printf("[!] Pilihan harus 1 atau 2: ");
        mode = bacaAngka();
    }

    urutkanKartu(mode);

    printf("[OK] Data berhasil diurutkan!\n");
    tampilkanKartu();
}

// 7. Cari kartu menggunakan Binary Search
void cariKartu() {
    if (jumlahKartu == 0) {
        printf("\n[!] Data kartu masih kosong.\n");
        return;
    }

    printf("\n--- Cari Kartu  ---\n");
    printf("Masukkan Nomor Kartu yang dicari: ");

    int idCari = bacaAngka();

    // Urutkan ID terlebih dahulu
    urutkanKartu(2);

    int kiri = 0;
    int kanan = jumlahKartu - 1;
    int ketemu = -1;

    while (kiri <= kanan) {
        int tengah = (kiri + kanan) / 2;

        if (kartu[tengah].id == idCari) {
            ketemu = tengah;
            break;
        } else if (kartu[tengah].id < idCari) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }

    if (ketemu != -1) {
        printf("[OK] Kartu ditemukan!\n");
        printf("ID     : %d\n", kartu[ketemu].id);
        printf("Nama   : %s\n", kartu[ketemu].nama);
        printf("Saldo  : Rp %d (", kartu[ketemu].saldo);

        cetakStatus(kartu[ketemu].saldo);
        printf(")\n");

        printf("Top-Up : Rp %d\n", kartu[ketemu].totalTopUp);
    } else {
        printf("[!] Kartu tidak ditemukan.\n");
    }
}

// 8. Muat 6 data contoh
void muatDataContoh() {
    struct KartuKRL contoh[6] = {
        {1005, "Samsudin Sumandi", 4000, 50000},
        {1002, "Lucia", 28000, 100000},
        {1008, "Dimas", 12000, 75000},
        {1001, "Nadia", 45000, 150000},
        {1006, "Bagas", 0, 40000},
        {1004, "Deski", 19500, 80000}
    };

    int masuk = 0;

    for (int i = 0; i < 6; i++) {
        if (jumlahKartu < MAX_KARTU &&
            cariPosisiId(contoh[i].id) == -1) {

            kartu[jumlahKartu] = contoh[i];
            jumlahKartu++;
            masuk++;
        }
    }

    printf("\n[OK] %d data contoh berhasil dimuat.\n", masuk);
}

// 9. Reset semua data
void resetSemuaData() {
    jumlahKartu = 0;
    jumlahHistori = 0;

    printf("\n[OK] Semua data dan histori telah dikosongkan.\n");
}

// Program utama
int main() {
    int pilihan;

    do {
        printf("\n=== PENCATATAN & TOP-UP SALDO KARTU KRL (%d/%d) ===\n",
               jumlahKartu, MAX_KARTU);

        printf("1. Tambah Kartu Baru\n");
        printf("2. Tampilkan Daftar Kartu\n");
        printf("3. Top-Up Saldo\n");
        printf("4. Catat Perjalanan KRL\n");
        printf("5. Rekap Laporan & Histori\n");
        printf("6. Urutkan Data\n");
        printf("7. Cari Kartu\n");
        printf("8. Muat 6 Data Contoh\n");
        printf("9. Reset Semua Data\n");
        printf("0. Keluar\n");

        printf("Pilih menu (0-9): ");
        pilihan = bacaAngka();

        switch (pilihan) {
            case 1:
                tambahKartu();
                break;

            case 2:
                tampilkanKartu();
                break;

            case 3:
                topUpSaldo();
                break;

            case 4:
                catatPerjalanan();
                break;

            case 5:
                rekapLaporan();
                break;

            case 6:
                menuUrutkan();
                break;

            case 7:
                cariKartu();
                break;

            case 8:
                muatDataContoh();
                break;

            case 9:
                resetSemuaData();
                break;

            case 0:
                printf("\nProgram selesai. Terima kasih!\n");
                break;

            default:
                printf("\n[!] Menu tidak valid, pilih angka 0 sampai 9.\n");
        }

    } while (pilihan != 0);

    return 0;
}
