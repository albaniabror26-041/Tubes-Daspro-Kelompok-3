/* ==============================================
   TUGAS BESAR PRAKTIKUM DASAR PEMROGRAMAN
   MARI PHOTO STUDIO - Booking Foto, Video, Desain & Live

   Kelompok:
   1. Yehezkiel Ginting (Ketua)       261402122
   2. Teko Yikwa                      261402079
   3. Giftsan Samekh Pasaribu         261402103
   4. Naurah Dzakiyah Wijaya          261402066
   5. Muhammad Azhar Fasciana D.      261402091
   6. Albani Muhammad Abror Harahap   261402041
   ============================================== */

/* BAGIAN 1 - YEHEZKIEL GINTING (261402122)
   Penggunaan header data.h, variabel global, main()
   Materi: Hello World, Variable & Data Types, Struct,
           Do-while, Switch */
#include <stdio.h>
#include <string.h>
#include "data.h"

#define RESET  "\033[0m"
#define MERAH  "\033[31m"
#define HIJAU  "\033[32m"
#define KUNING "\033[33m"
#define UNGU   "\033[35m"
#define CYAN   "\033[36m"
#define GARIS  "==========================================================================\n"

struct Booking booking[MAKS_BOOKING];
int jumlahBooking = 0;

/* ==================================================
   BAGIAN 2 - GIFTSAN SAMEKH PASARIBU (261402103)
   Struct Layanan, fungsi judul, data 29 layanan,
   fungsi input, validasi tanggal, dan daftar layanan
   Materi: Struct, Array of Struct, Array 2D, Input/Output (scanf),
           Operator, Percabangan, Do-while, Nested Loop
   ================================================== */

// Menampilkan judul dengan garis dan warna
void judul(char warna[], char teks[]) {
    printf("\n%s" GARIS "%s\n" GARIS RESET, warna, teks);
}

// ARRAY OF STRUCT: DATA 29 LAYANAN
struct Layanan daftarLayanan[JUMLAH_LAYANAN] = {
    // FOTOGRAFI (per sesi di studio)
    {"Foto Studio Personal",        1, 1,  150000},
    {"Foto Couple",                 1, 1,  250000},
    {"Foto Keluarga",               1, 1,  300000},
    {"Foto Wisuda",                 1, 1,  250000},
    {"Foto Produk",                 1, 1,  400000},
    {"Foto Maternity",              1, 1,  350000},
    {"Foto Baby / Newborn",         1, 1,  400000},
    {"Pas Foto & Foto CV",          1, 1,   50000},
    // VIDEOGRAFI (per hari)
    {"Video Prewedding",            2, 2, 1500000},
    {"Video Wedding Cinematic",     2, 2, 3500000},
    {"Video Company Profile",       2, 2, 2500000},
    {"Video Reels / TikTok",        2, 2,  500000},
    {"Video Klip Musik",            2, 2, 3000000},
    {"Video Dokumentasi Acara",     2, 2, 1200000},
    // DESAIN GRAFIS (deadline dari klien)
    {"Desain Logo",                 3, 3,  400000},
    {"Desain Poster",               3, 3,  150000},
    {"Desain Undangan Digital",     3, 3,  200000},
    {"Desain Feed Instagram",       3, 3,  300000},
    {"Desain Banner / Spanduk",     3, 3,  200000},
    {"Desain Kemasan Produk",       3, 3,  500000},
    // LIVE STREAMING (per hari)
    {"Live Streaming Event",        4, 4, 1000000},
    {"Live Podcast",                4, 4,  600000},
    {"Live Jualan Online",          4, 4,  350000},
    {"Live Konser / Ibadah",        4, 4, 1500000},
    // SPESIAL NATAL (khusus bulan Desember)
    {"Foto Keluarga Natal",         5, 1,  250000},
    {"Foto Couple Natal",           5, 1,  200000},
    {"Video Ucapan Natal",          5, 2,  750000},
    {"Desain Kartu Natal",          5, 3,  100000},
    {"Live Ibadah Natal",           5, 4, 1200000}
};

char namaKategori[6][20] = {"", "Fotografi", "Videografi", "Desain Grafis",
                            "Live Streaming", "Spesial Natal"};
char namaTipe[5][25] = {"", "Studio Foto (per sesi)", "Tim Video (per hari)",
                        "Tim Desain (deadline)", "Tim Live (per hari)"};
char labelTipe[5][10] = {"", "Per Sesi", "Per Hari", "Deadline", "Per Hari"};
char namaSesi[5][15] = {"", "08.00-11.00", "11.00-14.00", "14.00-17.00", "18.00-21.00"};
char namaStatus[3][10] = {"Aktif", "Selesai", "Batal"};

// Input angka (huruf ditolak)
int inputAngka(char pesan[]) {
    int angka, hasil;
    char c;

    do {
        printf("%s", pesan);
        hasil = scanf("%d", &angka);
        if (hasil != 1) {
            printf(MERAH "Input harus berupa angka!\n" RESET);
        }
        do {
            scanf("%c", &c);
        } while (c != '\n');
    } while (hasil != 1);

    return angka;
}

// Input angka dalam rentang min-max
int inputRentang(char pesan[], int min, int max) {
    int n;

    do {
        n = inputAngka(pesan);
        if (n < min || n > max) {
            printf(MERAH "Input harus %d-%d!\n" RESET, min, max);
        }
    } while (n < min || n > max);

    return n;
}

// Input nama (boleh spasi, maksimal 49 karakter)
void inputNama(char nama[]) {
    char c;
    int n = 0;

    do {
        scanf("%c", &c);
        if (c != '\n' && n < 49) {
            nama[n] = c;
            n++;
        }
    } while (c != '\n');

    nama[n] = '\0';
}

// Cek tanggal valid (termasuk tahun kabisat)
int tanggalValid(int d, int m, int y) {
    int hariBulan[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // OPERATOR: modulus (%) dan logika (&&, ||)
    if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) {
        hariBulan[2] = 29;
    }
    if (d < 1 || d > hariBulan[m]) {
        return 0;
    }
    return 1;
}

// NESTED LOOP: luar = kategori, dalam = layanan
void tampilkanLayanan() {
    int k, i;

    judul(CYAN, "                             DAFTAR LAYANAN");

    for (k = 1; k <= 5; k++) {
        if (k == 5) {
            printf(KUNING "\n>> %s (khusus tanggal di bulan Desember)\n" RESET, namaKategori[k]);
        } else {
            printf(UNGU "\n>> %s\n" RESET, namaKategori[k]);
        }
        for (i = 0; i < JUMLAH_LAYANAN; i++) {
            if (daftarLayanan[i].kategori == k) {
                printf("%2d. %-28s %-9s Rp%d\n", i + 1, daftarLayanan[i].nama,
                       labelTipe[daftarLayanan[i].tipe], daftarLayanan[i].harga);
            }
        }
    }
    printf(GARIS);
    printf("Diskon     : 5%% (harga >= Rp1.000.000), 10%% (harga >= Rp2.000.000)\n");
    printf(KUNING "Promo Natal: tambahan diskon 10%% untuk jadwal di bulan Desember\n" RESET);
}

/* ==================================================
   BAGIAN 3 - TEKO YIKWA (261402079)
   Tampilan menu, waktu booking, dan daftar booking
   Materi: Input/Output (printf), Percabangan (if-else),
           Perulangan (while), Array
   ================================================== */

void tampilkanMenu() {
    judul(CYAN, "                 MARI PHOTO STUDIO - FOTO | VIDEO | DESAIN | LIVE");
    printf(KUNING "   *** PROMO NATAL: diskon 10%% untuk semua booking di bulan Desember! ***\n" RESET);
    printf("1. Daftar Layanan\n");
    printf("2. Booking Baru\n");
    printf("3. Cek Jadwal\n");
    printf("4. Daftar Booking\n");
    printf("5. Cari Booking\n");
    printf("6. Ubah Status Booking\n");
    printf("7. Rekap Pendapatan\n");
    printf("0. Keluar\n");
    printf(CYAN GARIS RESET);
}

// Mengembalikan tipe jadwal dari booking ke-i
int tipeBooking(int i) {
    return daftarLayanan[booking[i].layanan].tipe;
}

// Menulis waktu booking sesuai tipenya
void cetakWaktu(int i) {
    int tipe = tipeBooking(i);

    if (tipe == 1) {
        printf("%-12s", namaSesi[booking[i].sesi]);
    } else if (tipe == 3) {
        printf("%-12s", "Deadline");
    } else {
        printf("%-12s", "Seharian");
    }
}

void tampilkanSatuBooking(int i) {
    printf("\nID Booking  : %d\n", i + 1);
    printf("Nama Klien  : %s\n", booking[i].nama);
    printf("Layanan     : %s\n", daftarLayanan[booking[i].layanan].nama);
    printf("Jadwal      : %02d/%02d/%d, ", booking[i].tanggal, booking[i].bulan, booking[i].tahun);
    cetakWaktu(i);
    printf("\n");
    printf("Total Bayar : Rp%d\n", booking[i].total);
    printf("Status      : %s\n", namaStatus[booking[i].status]);
    printf("-----------------------------------------------\n");
}

// PERULANGAN WHILE: menampilkan semua booking
void daftarBooking() {
    int i = 0;

    judul(CYAN, "                             DAFTAR BOOKING");

    if (jumlahBooking == 0) {
        printf(MERAH "Belum ada booking!\n" RESET);
        return;
    }
    while (i < jumlahBooking) {
        tampilkanSatuBooking(i);
        i++;
    }
}

/* ==================================================
   BAGIAN 4 - NAURAH DZAKIYAH WIJAYA (261402066)
   Penyimpanan data ke file dan perhitungan diskon
   Materi: File Handling, Percabangan (if-else), Operator
   ================================================== */

// Menyimpan seluruh booking ke file agar tidak hilang
void simpanData() {
    FILE *fp = fopen(NAMA_FILE, "wb");

    if (fp == NULL) {
        printf(MERAH "Gagal menyimpan data!\n" RESET);
        return;
    }
    fwrite(&jumlahBooking, sizeof(int), 1, fp);
    fwrite(booking, sizeof(struct Booking), jumlahBooking, fp);
    fclose(fp);
}

// Membaca data booking dari file saat program dibuka
void bacaData() {
    FILE *fp = fopen(NAMA_FILE, "rb");

    if (fp == NULL) {
        return;   // file belum ada (program baru pertama kali dijalankan)
    }
    fread(&jumlahBooking, sizeof(int), 1, fp);
    if (jumlahBooking < 0 || jumlahBooking > MAKS_BOOKING) {
        jumlahBooking = 0;   // file rusak / versi lama
    }
    fread(booking, sizeof(struct Booking), jumlahBooking, fp);
    fclose(fp);
}

// Diskon berdasarkan harga
int hitungDiskon(int harga) {
    if (harga >= 2000000) {
        return harga * 10 / 100;
    } else if (harga >= 1000000) {
        return harga * 5 / 100;
    } else {
        return 0;
    }
}

// Promo Natal: tambahan 10% jika jadwal di bulan Desember
int hitungDiskonNatal(int harga, int bulan) {
    if (bulan == 12) {
        return harga * 10 / 100;
    }
    return 0;
}

/* ==================================================
   BAGIAN 5 - MUHAMMAD AZHAR FASCIANA DARISTAN (261402091)
   Ubah status, cari booking, dan rekap pendapatan
   Materi: Pointer, Recursive Function, String,
           Nested Loop, Float & Type Casting
   ================================================== */

// POINTER: mengubah status booking langsung di memori
void ubahStatus(struct Booking *b, int statusBaru) {
    b->status = statusBaru;
}

void menuUbahStatus() {
    int id, pilih;

    judul(KUNING, "                          UBAH STATUS BOOKING");

    if (jumlahBooking == 0) {
        printf(MERAH "Belum ada booking!\n" RESET);
        return;
    }
    id = inputRentang("Masukkan ID booking: ", 1, jumlahBooking);
    tampilkanSatuBooking(id - 1);

    if (booking[id - 1].status != 0) {
        printf(MERAH "Booking ini sudah %s, tidak bisa diubah.\n" RESET,
               namaStatus[booking[id - 1].status]);
        return;
    }

    printf("1. Tandai Selesai\n2. Batalkan Booking\n");
    pilih = inputRentang("Pilih: ", 1, 2);

    // POINTER: kirim alamat booking ke fungsi ubahStatus
    ubahStatus(&booking[id - 1], pilih);
    simpanData();
    printf(HIJAU "Status booking ID %d sekarang: %s\n" RESET, id, namaStatus[pilih]);
}

void cariBooking() {
    char cari[50];
    int i, ketemu = 0;

    judul(CYAN, "                              CARI BOOKING");
    printf("Masukkan nama klien: ");
    inputNama(cari);

    for (i = 0; i < jumlahBooking; i++) {
        if (strstr(booking[i].nama, cari) != NULL) {
            tampilkanSatuBooking(i);
            ketemu++;
        }
    }
    if (ketemu == 0) {
        printf(MERAH "Booking atas nama \"%s\" tidak ditemukan!\n" RESET, cari);
    }
}

// REKURSI: menjumlahkan pendapatan semua booking yang tidak batal
int hitungPendapatan(int index) {
    if (index == jumlahBooking) {
        return 0;
    }
    if (booking[index].status == 2) {
        return hitungPendapatan(index + 1);
    }
    return booking[index].total + hitungPendapatan(index + 1);
}

void rekapitulasi() {
    int k, i, jumlah, uang, aktif = 0;
    float rataRata;   // TIPE DATA FLOAT (bilangan desimal)

    judul(UNGU, "                           REKAP PENDAPATAN");

    if (jumlahBooking == 0) {
        printf(MERAH "Belum ada booking!\n" RESET);
        return;
    }

    printf("Jumlah Booking   : %d\n", jumlahBooking);
    printf(HIJAU "Total Pendapatan : Rp%d\n" RESET, hitungPendapatan(0));

    for (i = 0; i < jumlahBooking; i++) {
        if (booking[i].status != 2) {
            aktif++;
        }
    }
    if (aktif > 0) {
        rataRata = (float) hitungPendapatan(0) / aktif;   // type casting
        printf("Rata-rata/Booking: Rp%.2f\n", rataRata);
    }

    // NESTED LOOP: luar = kategori, dalam = semua booking
    judul(CYAN, "                        PENDAPATAN PER KATEGORI");
    for (k = 1; k <= 5; k++) {
        jumlah = 0;
        uang = 0;
        for (i = 0; i < jumlahBooking; i++) {
            if (daftarLayanan[booking[i].layanan].kategori == k && booking[i].status != 2) {
                jumlah++;
                uang += booking[i].total;
            }
        }
        printf("%-15s : %2d booking, Rp%d\n", namaKategori[k], jumlah, uang);
    }
    printf(GARIS);
}

/* ==================================================
   BAGIAN 6 - ALBANI MUHAMMAD ABROR HARAHAP (261402041)
   Sistem jadwal (cek bentrok, cek jadwal 2 tahap)
   dan proses booking baru
   Materi: Nested Loop, Percabangan Bertingkat, Struct,
           Perulangan, Logika Jadwal
   ================================================== */

// 1 jika booking ke-i masih aktif dan tanggalnya sama
int tanggalSama(int i, int d, int m, int y) {
    if (booking[i].status == 2) {
        return 0;
    }
    if (booking[i].tanggal == d && booking[i].bulan == m && booking[i].tahun == y) {
        return 1;
    }
    return 0;
}

// Mengembalikan 1 jika jadwal sudah dipakai booking lain
int cekBentrok(int d, int m, int y, int tipe, int sesi) {
    int i;

    if (tipe == 3) {
        return 0;   // desain hanya deadline, tidak bisa bentrok
    }
    for (i = 0; i < jumlahBooking; i++) {
        if (tanggalSama(i, d, m, y) == 1 && tipeBooking(i) == tipe) {
            if (tipe != 1) {
                return 1;   // video/live: 1 tim untuk seharian penuh
            }
            if (booking[i].sesi == sesi) {
                return 1;   // foto: bentrok jika sesinya sama
            }
        }
    }
    return 0;
}

// TAHAP 1: tampilkan semua jadwal yang sudah dibooking untuk satu tipe
void tampilkanJadwalTipe(int tipe) {
    int i, ada = 0;

    printf(UNGU "\n>> %s\n" RESET, namaTipe[tipe]);
    for (i = 0; i < jumlahBooking; i++) {
        if (booking[i].status == 0 && tipeBooking(i) == tipe) {
            printf("   %02d/%02d/%d  ", booking[i].tanggal, booking[i].bulan, booking[i].tahun);
            cetakWaktu(i);
            printf(" %-28s %s\n", daftarLayanan[booking[i].layanan].nama, booking[i].nama);
            ada = 1;
        }
    }
    if (ada == 0) {
        printf(HIJAU "   Belum ada jadwal yang dibooking\n" RESET);
    }
}

// TAHAP 2: detail ketersediaan pada satu tanggal
void tampilkanJadwalTanggal(int d, int m, int y) {
    int s, i, tipe, ada;

    printf("\nKetersediaan tanggal %02d/%02d/%d:\n", d, m, y);
    printf(GARIS);

    // NESTED LOOP: luar = sesi, dalam = cari booking foto
    printf(UNGU "Studio Foto\n" RESET);
    for (s = 1; s <= 4; s++) {
        ada = 0;
        for (i = 0; i < jumlahBooking; i++) {
            if (tanggalSama(i, d, m, y) == 1 && tipeBooking(i) == 1 && booking[i].sesi == s) {
                printf(MERAH "   %s : TERISI - %s\n" RESET, namaSesi[s], booking[i].nama);
                ada = 1;
            }
        }
        if (ada == 0) {
            printf(HIJAU "   %s : KOSONG\n" RESET, namaSesi[s]);
        }
    }

    // NESTED LOOP: luar = tim (video, live), dalam = cari booking
    for (tipe = 2; tipe <= 4; tipe = tipe + 2) {
        printf(UNGU "%s\n" RESET, namaTipe[tipe]);
        ada = 0;
        for (i = 0; i < jumlahBooking; i++) {
            if (tanggalSama(i, d, m, y) == 1 && tipeBooking(i) == tipe) {
                printf(MERAH "   TERISI - %s (%s)\n" RESET,
                       booking[i].nama, daftarLayanan[booking[i].layanan].nama);
                ada = 1;
            }
        }
        if (ada == 0) {
            printf(HIJAU "   KOSONG\n" RESET);
        }
    }

    // Desain: hanya informasi deadline di hari itu
    printf(UNGU "Deadline Desain\n" RESET);
    ada = 0;
    for (i = 0; i < jumlahBooking; i++) {
        if (tanggalSama(i, d, m, y) == 1 && tipeBooking(i) == 3) {
            printf(KUNING "   %s (%s)\n" RESET, daftarLayanan[booking[i].layanan].nama, booking[i].nama);
            ada++;
        }
    }
    if (ada == 0) {
        printf("   Tidak ada deadline\n");
    }
    printf(GARIS);
}

void cekJadwal() {
    int t, d, m, y, lagi;

    // TAHAP 1: tampilkan dulu semua jadwal yang sudah dibooking
    judul(CYAN, "                     JADWAL YANG SUDAH DIBOOKING");
    for (t = 1; t <= 4; t++) {
        tampilkanJadwalTipe(t);
    }
    printf(GARIS);

    // TAHAP 2: klien mengecek tanggal yang diinginkan (bisa berkali-kali)
    do {
        printf("\nCek tanggal yang diinginkan\n");
        d = inputRentang("Tanggal (1-31)   : ", 1, 31);
        m = inputRentang("Bulan (1-12)     : ", 1, 12);
        y = inputRentang("Tahun (2025-2030): ", 2025, 2030);

        if (tanggalValid(d, m, y) == 0) {
            printf(MERAH "Tanggal tidak ada di kalender!\n" RESET);
        } else {
            tampilkanJadwalTanggal(d, m, y);
        }
        lagi = inputRentang("Cek tanggal lain? (1 = Ya, 0 = Tidak): ", 0, 1);
    } while (lagi == 1);
}

void bookingBaru() {
    struct Booking b;
    int pilih, tipe, harga, diskon, diskonNatal, valid;

    if (jumlahBooking >= MAKS_BOOKING) {
        printf(MERAH "\nData booking penuh!\n" RESET);
        return;
    }

    judul(UNGU, "                              BOOKING BARU");

    // Nama klien (tidak boleh kosong)
    do {
        printf("Nama Klien: ");
        inputNama(b.nama);
        if (b.nama[0] == '\0') {
            printf(MERAH "Nama tidak boleh kosong!\n" RESET);
        }
    } while (b.nama[0] == '\0');

    // Pilih layanan
    tampilkanLayanan();
    pilih = inputRentang("\nPilih layanan (1-29): ", 1, JUMLAH_LAYANAN);
    b.layanan = pilih - 1;
    tipe = daftarLayanan[b.layanan].tipe;
    printf(CYAN "\nLayanan dipilih: %s (%s)\n" RESET,
           daftarLayanan[b.layanan].nama, labelTipe[tipe]);

    // Tampilkan dulu jadwal yang sudah dibooking untuk tipe ini
    judul(CYAN, "                     JADWAL YANG SUDAH DIBOOKING");
    tampilkanJadwalTipe(tipe);
    printf(GARIS);

    // Pilih tanggal (dan sesi untuk foto), diulang sampai valid
    do {
        valid = 1;
        b.sesi = 0;

        if (tipe == 3) {
            printf("\nMasukkan tanggal DEADLINE dari klien\n");
        } else {
            printf("\nMasukkan tanggal acara\n");
        }
        b.tanggal = inputRentang("Tanggal (1-31)   : ", 1, 31);
        b.bulan   = inputRentang("Bulan (1-12)     : ", 1, 12);
        b.tahun   = inputRentang("Tahun (2025-2030): ", 2025, 2030);

        if (tanggalValid(b.tanggal, b.bulan, b.tahun) == 0) {
            printf(MERAH "Tanggal tidak ada di kalender!\n" RESET);
            valid = 0;
        } else if (daftarLayanan[b.layanan].kategori == 5 && b.bulan != 12) {
            printf(MERAH "Paket Spesial Natal hanya untuk tanggal di bulan Desember!\n" RESET);
            valid = 0;
        } else {
            if (tipe == 1) {
                printf("\nSesi:\n1. %s\n2. %s\n3. %s\n4. %s\n",
                       namaSesi[1], namaSesi[2], namaSesi[3], namaSesi[4]);
                b.sesi = inputRentang("Pilih sesi (1-4): ", 1, 4);
            }
            if (cekBentrok(b.tanggal, b.bulan, b.tahun, tipe, b.sesi) == 1) {
                printf(MERAH "Jadwal bentrok! Pilih tanggal atau sesi lain.\n" RESET);
                valid = 0;
            }
        }
    } while (valid == 0);

    // Perhitungan
    harga = daftarLayanan[b.layanan].harga;
    diskon = hitungDiskon(harga);
    diskonNatal = hitungDiskonNatal(harga, b.bulan);
    b.total = harga - diskon - diskonNatal;

    judul(CYAN, "                           RINCIAN PEMBAYARAN");
    printf("Layanan      : %s\n", daftarLayanan[b.layanan].nama);
    printf("Harga        : Rp%d\n", harga);
    printf("Diskon       : Rp%d\n", diskon);
    if (diskonNatal > 0) {
        printf(KUNING "Diskon Natal : Rp%d\n" RESET, diskonNatal);
    }
    printf(KUNING "Total Bayar  : Rp%d\n" RESET, b.total);

    // Pembayaran
    do {
        b.bayar = inputAngka("\nMasukkan uang pembayaran: ");
        if (b.bayar < b.total) {
            printf(MERAH "Uang pembayaran tidak mencukupi!\n" RESET);
        }
    } while (b.bayar < b.total);

    b.status = 0;
    booking[jumlahBooking] = b;
    jumlahBooking++;
    simpanData();

    // Bukti booking
    judul(HIJAU, "                             BUKTI BOOKING");
    printf("ID Booking   : %d\n", jumlahBooking);
    printf("Nama Klien   : %s\n", b.nama);
    printf("Layanan      : %s (%s)\n", daftarLayanan[b.layanan].nama,
           namaKategori[daftarLayanan[b.layanan].kategori]);
    printf("Jadwal       : %02d/%02d/%d, ", b.tanggal, b.bulan, b.tahun);
    cetakWaktu(jumlahBooking - 1);
    printf("\n");
    printf(KUNING "Total Bayar  : Rp%d\n" RESET, b.total);
    printf("Uang Bayar   : Rp%d\n", b.bayar);
    printf("Kembalian    : Rp%d\n", b.bayar - b.total);
    if (b.bulan == 12) {
        printf(HIJAU GARIS "                  SELAMAT NATAL & TERIMA KASIH TELAH BOOKING!\n" GARIS RESET);
    } else {
        printf(HIJAU GARIS "                       TERIMA KASIH TELAH BOOKING!\n" GARIS RESET);
    }
}

/* ==================================================
   BAGIAN 1 (lanjutan) - YEHEZKIEL GINTING
   Program utama: main()
   ================================================== */

int main() {
    int menu;

    bacaData();   // FILE HANDLING: ambil data lama

    printf(HIJAU "\nHalo Guys! Selamat datang di Mari Photo Studio\n" RESET);
    printf("Data booking tersimpan: %d\n", jumlahBooking);

    do {
        tampilkanMenu();
        menu = inputAngka("Pilih menu: ");

        switch (menu) {
            case 1:
                tampilkanLayanan();
                break;
            case 2:
                bookingBaru();
                break;
            case 3:
                cekJadwal();
                break;
            case 4:
                daftarBooking();
                break;
            case 5:
                cariBooking();
                break;
            case 6:
                menuUbahStatus();
                break;
            case 7:
                rekapitulasi();
                break;
            case 0:
                simpanData();
                printf(HIJAU "\nTerima kasih telah menggunakan Mari Photo Studio!\n" RESET);
                break;
            default:
                printf(MERAH "\nMenu tidak tersedia!\n" RESET);
        }
    } while (menu != 0);

    return 0;
}