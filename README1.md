# Mari Photo Studio – Sistem Booking

Program bahasa C berbasis terminal untuk mengelola pemesanan layanan **foto, video, desain grafis, dan live streaming** pada sebuah studio kreatif.

**Tugas Besar Praktikum Dasar Pemrograman**

## Anggota Kelompok

| No | Nama | NIM | Bagian di Kode |
|----|------|-----|----------------|
| 1 | Yehezkiel Ginting (Ketua) | 261402122 | `data.h`, variabel global, `main()` |
| 2 | Teko Yikwa | 261402079 | Menu, tampilan waktu, daftar booking |
| 3 | Giftsan Samekh Pasaribu | 261402103 | Data 29 layanan, input, validasi tanggal, daftar layanan |
| 4 | Naurah Dzakiyah Wijaya | 261402066 | Penyimpanan file dan perhitungan diskon |
| 5 | Muhammad Azhar Fasciana D. | 261402091 | Ubah status, cari booking, rekap pendapatan |
| 6 | Albani Muhammad Abror Harahap | 261402041 | Sistem jadwal, cek bentrok, booking baru |

---

## 1. Deskripsi & Skenario Program

**Masalah nyata.** Studio kreatif skala kecil biasanya mencatat pesanan lewat chat atau buku catatan. Akibatnya:

- jadwal klien bisa **bentrok** (dua klien di sesi atau hari yang sama),
- perhitungan **harga dan diskon** sering salah,
- **status** pesanan (aktif, selesai, batal) tidak terlacak,
- **pendapatan** sulit direkap, dan data hilang ketika catatan hilang.

**Solusi.** Mari Photo Studio mencatat seluruh proses pemesanan secara terstruktur. Program ini:

1. menampilkan **29 layanan** dalam 5 kategori (Fotografi, Videografi, Desain Grafis, Live Streaming, Spesial Natal),
2. menerima booking baru lengkap dengan validasi tanggal (termasuk tahun kabisat) dan **pengecekan bentrok jadwal**,
3. menghitung **diskon bertingkat** dan **promo Natal**, lalu memproses pembayaran dan mencetak bukti booking,
4. menyimpan semua data ke **file biner** sehingga tetap ada saat program dibuka kembali,
5. menyediakan pencarian booking, perubahan status, dan rekap pendapatan.

**Aturan jadwal per jenis layanan:**

| Kategori | Tipe | Aturan Jadwal | Aturan Bentrok |
|----------|------|---------------|----------------|
| Foto | 1 (Sesi) | Pilih 1 dari 4 sesi: 08.00-11.00, 11.00-14.00, 14.00-17.00, 18.00-21.00 | Bentrok jika tanggal dan sesi sama |
| Video | 2 (Hari) | Seharian penuh | Bentrok jika tanggal sama (1 tim video) |
| Desain | 3 (Deadline) | Tanggal deadline dari klien | Tidak pernah bentrok |
| Live | 4 (Hari) | Seharian penuh | Bentrok jika tanggal sama (1 tim live) |
| Spesial Natal | 5 | Mengikuti tipe layanannya (sesi, hari, deadline, atau hari) | Hanya bisa dipesan untuk tanggal di **bulan Desember** |

**Aturan diskon:**

| Kondisi | Diskon |
|---------|--------|
| Harga ≥ Rp1.000.000 | 5% |
| Harga ≥ Rp2.000.000 | 10% (menggantikan diskon 5%) |
| Jadwal di bulan Desember | Tambahan 10% (promo Natal) |

Total bayar = harga − diskon harga − diskon Natal. Booking yang berstatus *Batal* tidak dihitung ke pendapatan dan tidak memblokir jadwal.

---

## 2. Alur Program

1. Program dijalankan, lalu `bacaData()` membaca `data_booking.dat`. Jika file belum ada, program mulai dengan data kosong.
2. Program menyapa pengguna dan menampilkan jumlah booking tersimpan.
3. Menu utama ditampilkan (do-while), dan pengguna memilih menu lewat `switch`:

| Menu | Alur |
|------|------|
| **1. Daftar Layanan** | Tampilkan layanan per kategori beserta harga dan aturan diskon |
| **2. Booking Baru** | Input nama → pilih layanan → lihat jadwal terisi untuk tipe itu → input tanggal (dan sesi untuk foto) → validasi tanggal, promo Natal, dan bentrok (ulang jika gagal) → hitung diskon dan total → input uang bayar (ulang jika kurang) → simpan ke file → cetak bukti booking |
| **3. Cek Jadwal** | Tampilkan semua jadwal terisi per tipe → pengguna cek ketersediaan tanggal tertentu (bisa berulang) |
| **4. Daftar Booking** | Tampilkan seluruh booking |
| **5. Cari Booking** | Input nama → tampilkan booking yang namanya mengandung kata tersebut |
| **6. Ubah Status** | Pilih ID booking → jika masih Aktif, ubah menjadi Selesai atau Batal → simpan ke file |
| **7. Rekap Pendapatan** | Tampilkan jumlah booking, total pendapatan, rata-rata, dan pendapatan per kategori |
| **0. Keluar** | `simpanData()` lalu program berhenti |
| Lainnya | Pesan "Menu tidak tersedia!" |

4. Selesai satu menu, program kembali ke menu utama sampai pengguna memilih `0`.

```
 [Mulai]
    │
 [bacaData: baca data_booking.dat]
    │
 [Tampilkan menu] ◄──────────────────────────┐
    │                                         │
 [Input pilihan] ──► switch(menu) ──► [Proses menu 1-7]
    │
  menu = 0
    │
 [simpanData] ──► [Selesai]
```

Alur detail **Booking Baru**:

```
 Input nama ─► Pilih layanan ─► Input tanggal ─► Tanggal valid? ──tidak──┐
                                      ▲               │ ya               │
                                      │      Layanan Natal & bulan ≠ 12? │
                                      │               │ tidak            │
                                      │      (foto) pilih sesi           │
                                      │               │                  │
                                      │        Jadwal bentrok? ──ya──────┤
                                      └───────────────────────────────── ┘
                                                      │ tidak
              Hitung diskon & total ─► Input bayar (≥ total) ─► Simpan ─► Bukti booking
```

---

## 3. Struktur Data & Variabel Utama

### Struct (didefinisikan di `data.h`)

**`struct Booking`** – satu data pemesanan

| Atribut | Tipe | Keterangan |
|---------|------|------------|
| `nama` | `char[50]` | Nama klien |
| `layanan` | `int` | Indeks layanan pada array `daftarLayanan` (0–28) |
| `tanggal`, `bulan`, `tahun` | `int` | Tanggal jadwal (untuk desain: tanggal deadline) |
| `sesi` | `int` | 1–4 untuk foto, 0 untuk layanan lain |
| `total` | `int` | Total yang harus dibayar setelah diskon |
| `bayar` | `int` | Uang yang dibayarkan klien |
| `status` | `int` | 0 = Aktif, 1 = Selesai, 2 = Batal |

**`struct Layanan`** – satu jenis layanan

| Atribut | Tipe | Keterangan |
|---------|------|------------|
| `nama` | `char[35]` | Nama layanan |
| `kategori` | `int` | 1 Foto, 2 Video, 3 Desain, 4 Live, 5 Natal |
| `tipe` | `int` | 1 Sesi, 2 Hari, 3 Deadline, 4 Hari (live) |
| `harga` | `int` | Harga dasar (Rupiah) |

### Konstanta (macro di `data.h`)

| Nama | Nilai | Keterangan |
|------|-------|------------|
| `MAKS_BOOKING` | 100 | Kapasitas maksimum booking |
| `JUMLAH_LAYANAN` | 29 | Jumlah layanan |
| `NAMA_FILE` | `"data_booking.dat"` | Nama file penyimpanan |

### Konstanta tampilan (macro di `mari.c`)

`RESET`, `MERAH`, `HIJAU`, `KUNING`, `UNGU`, `CYAN` (kode warna ANSI) dan `GARIS` (garis pemisah).

### Variabel global (di `mari.c`)

| Nama | Tipe | Keterangan |
|------|------|------------|
| `booking[MAKS_BOOKING]` | `struct Booking[]` | Penampung seluruh data booking |
| `jumlahBooking` | `int` | Jumlah booking yang tersimpan saat ini |
| `daftarLayanan[JUMLAH_LAYANAN]` | `struct Layanan[]` | Data 29 layanan (array of struct, sudah terisi) |
| `namaKategori[6][20]` | `char[][]` | Nama kategori, indeks 1–5 |
| `namaTipe[5][25]` | `char[][]` | Nama tim per tipe (untuk tampilan jadwal) |
| `labelTipe[5][10]` | `char[][]` | Label tipe: Per Sesi, Per Hari, Deadline |
| `namaSesi[5][15]` | `char[][]` | Jam tiap sesi foto, indeks 1–4 |
| `namaStatus[3][10]` | `char[][]` | Teks status: Aktif, Selesai, Batal |

---

## 4. Daftar Fungsi & Prosedur

Program terdiri dari dua file: **`data.h`** (konstanta dan deklarasi struct) dan **`mari.c`** (seluruh fungsi dan `main()`). Pengelompokan fungsi di `mari.c`:

### Tampilan & input umum

| Fungsi | Parameter | Kegunaan |
|--------|-----------|----------|
| `judul` | `char warna[]`, `char teks[]` | Menampilkan judul berwarna dengan garis pembatas |
| `inputAngka` | `char pesan[]` | Meminta input angka; mengulang jika yang dimasukkan bukan angka. Mengembalikan `int` |
| `inputRentang` | `char pesan[]`, `int min`, `int max` | Meminta angka dalam rentang min–max; mengulang jika di luar rentang |
| `inputNama` | `char nama[]` | Membaca teks nama (boleh spasi, maks. 49 karakter) |
| `tanggalValid` | `int d`, `int m`, `int y` | Mengecek tanggal ada di kalender (termasuk tahun kabisat). Mengembalikan 1/0 |

### Layanan, menu, dan daftar booking

| Fungsi | Parameter | Kegunaan |
|--------|-----------|----------|
| `tampilkanMenu` | – | Menampilkan menu utama dan info promo Natal |
| `tampilkanLayanan` | – | Menampilkan 29 layanan per kategori beserta harga dan aturan diskon |
| `tipeBooking` | `int i` | Mengembalikan tipe jadwal (1–4) dari booking ke-`i` |
| `cetakWaktu` | `int i` | Mencetak waktu booking ke-`i` (nama sesi / "Deadline" / "Seharian") |
| `tampilkanSatuBooking` | `int i` | Menampilkan detail satu booking |
| `daftarBooking` | – | Menampilkan seluruh booking |
| `cariBooking` | – | Mencari booking berdasarkan nama klien (`strstr`, pencarian sebagian kata) |
| `menuUbahStatus` | – | Menu untuk memilih booking dan mengubah statusnya |
| `ubahStatus` | `struct Booking *b`, `int statusBaru` | Mengubah status booking lewat pointer |

### File & perhitungan

| Fungsi | Parameter | Kegunaan |
|--------|-----------|----------|
| `simpanData` | – | Menulis `jumlahBooking` dan array `booking` ke `data_booking.dat` |
| `bacaData` | – | Membaca data dari file saat program dibuka (dengan pengecekan data rusak) |
| `hitungDiskon` | `int harga` | Diskon harga: 10% (≥ 2 juta), 5% (≥ 1 juta), selain itu 0 |
| `hitungDiskonNatal` | `int harga`, `int bulan` | Diskon Natal 10% jika bulan = 12 |
| `hitungPendapatan` | `int index` | **Rekursif**: menjumlahkan total semua booking yang tidak batal, mulai dari `index` |
| `rekapitulasi` | – | Menampilkan total pendapatan, rata-rata, dan pendapatan per kategori |

### Sistem jadwal & booking

| Fungsi | Parameter | Kegunaan |
|--------|-----------|----------|
| `tanggalSama` | `int i`, `int d`, `int m`, `int y` | 1 jika booking ke-`i` tidak batal dan tanggalnya sama dengan `d/m/y` |
| `cekBentrok` | `int d`, `int m`, `int y`, `int tipe`, `int sesi` | 1 jika jadwal sudah dipakai booking lain (aturan per tipe) |
| `tampilkanJadwalTipe` | `int tipe` | Menampilkan semua jadwal aktif untuk satu tipe layanan |
| `tampilkanJadwalTanggal` | `int d`, `int m`, `int y` | Menampilkan ketersediaan (kosong/terisi) pada satu tanggal |
| `cekJadwal` | – | Menu cek jadwal dua tahap (semua jadwal, lalu per tanggal) |
| `bookingBaru` | – | Proses lengkap booking baru: input, validasi, hitung, bayar, simpan, bukti |
| `main` | – | Membaca data, menampilkan menu, dan memanggil fungsi sesuai pilihan |

---

## 5. Implementasi Teknis Tambahan

| Konsep | Lokasi di Kode |
|--------|----------------|
| **File Handling** | `simpanData()` (`fopen "wb"`, `fwrite`, `fclose`) dan `bacaData()` (`fopen "rb"`, `fread`, `fclose`) di `mari.c`. Data dibaca di awal `main()`, dan disimpan setelah booking baru (`bookingBaru`), setelah ubah status (`menuUbahStatus`), dan saat keluar (menu 0). File berupa biner `data_booking.dat`: 1 `int` jumlah data diikuti array `struct Booking`. |
| **Pointer** | `ubahStatus(struct Booking *b, int statusBaru)` mengubah field `status` lewat `b->status`. Dipanggil dari `menuUbahStatus()` dengan `ubahStatus(&booking[id - 1], pilih)`. Pointer file `FILE *fp` juga dipakai di `simpanData()` dan `bacaData()`. |
| **Nested Loop** | `tampilkanLayanan()` (luar: kategori 1–5, dalam: 29 layanan). `rekapitulasi()` (luar: kategori, dalam: seluruh booking untuk pendapatan per kategori). `tampilkanJadwalTanggal()` (luar: sesi foto atau tipe tim, dalam: seluruh booking). |
| **Struct & Array of Struct** | `struct Booking` dan `struct Layanan` di `data.h`; array `booking[]` dan `daftarLayanan[]` di `mari.c`. |
| **Rekursi** | `hitungPendapatan(int index)` menjumlahkan pendapatan secara rekursif. |
| **Array 2D / String** | `namaKategori`, `namaTipe`, `labelTipe`, `namaSesi`, `namaStatus` (array 2D karakter). `strstr()` dipakai di `cariBooking()`. |
| **Type Casting** | `rekapitulasi()`: `(float) hitungPendapatan(0) / aktif` untuk rata-rata. |
| **Percabangan & Perulangan** | `switch` di `main()`; `do-while` untuk menu dan validasi input; `while` di `daftarBooking()`; `for` di banyak fungsi; `if-else` bertingkat di `bookingBaru()`. |

---

## 6. Cara Menjalankan Program

Pastikan **GCC** sudah terpasang. Letakkan `mari.c` dan `data.h` dalam **folder yang sama** (karena `mari.c` memanggil `#include "data.h"`).

**Kompilasi:**

```bash
gcc -std=c11 -Wall -Wextra mari.c -o Mari.exe
```

`data.h` adalah header, jadi tidak perlu ikut ditulis pada perintah kompilasi; cukup `mari.c` yang dikompilasi.

**Menjalankan (Windows):**

1. Buka File Explorer dan masuk ke folder yang berisi `mari.c` dan `data.h`.
2. Ketik `cmd` pada address bar, lalu tekan Enter.
3. Kompilasi dengan perintah di atas, lalu jalankan:

```
.\Mari.exe
```

**Menjalankan (Linux / macOS):**

```bash
gcc -std=c11 -Wall -Wextra mari.c -o Mari
./Mari
```

> Tampilan berwarna memakai kode ANSI. Gunakan Windows Terminal, PowerShell, atau CMD pada Windows 10 ke atas agar warna tampil benar.

---

## 7. Penyimpanan Data

Data booking disimpan di file biner **`data_booking.dat`** pada folder kerja program. File ini dibuat otomatis saat booking pertama disimpan.

**Catatan:** Jangan menghapus atau memindahkan `data_booking.dat` jika ingin mempertahankan data booking. Jika struktur `struct Booking` diubah, hapus file lama agar tidak terbaca sebagai data rusak.
