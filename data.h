#ifndef DATA_H
#define DATA_H

/* Header buatan Mari Photo Studio: konstanta dan deklarasi struct. */

#define MAKS_BOOKING   100
#define JUMLAH_LAYANAN 29
#define NAMA_FILE      "data_booking.dat"

struct Booking {
    char nama[50];
    int layanan;    // indeks layanan (0-28)
    int tanggal, bulan, tahun;
    int sesi;       // 1-4 untuk foto, 0 untuk lainnya
    int total, bayar;
    int status;     // 0 Aktif, 1 Selesai, 2 Batal
};

struct Layanan {
    char nama[35];
    int kategori;   // 1 Foto, 2 Video, 3 Desain, 4 Live, 5 Natal
    int tipe;       // 1 Sesi, 2 Hari, 3 Deadline, 4 Hari
    int harga;
};

#endif
