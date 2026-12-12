# Mari Photo Studio – Sistem Booking

Program bahasa C yang dibuat untuk mengelola pemesanan layanan foto, video, desain grafis, dan live streaming.

## Cara Kompilasinya

Pastikan compiler GCC sudah terpasang. Buka terminal pada folder yang berisi file `PRAKTIKUM DASPRO 2(1).c`, lalu jalankan:

```bash
gcc -std=c11 -Wall -Wextra mari.c -o Mari.exe  
```

Jalankan program:

windows = buka file explorer,masuk ke folder yang berisikan file mari.c , lalu ketik "cmd" di address bar, jalankan perintah .\Mari.exe

## Cara Kerja Program

Saat programnya dijalankan, program membaca data booking yang tersimpan di file `data_booking.dat`. Setelah itu, pengguna dapat memilih menu:

1. **Daftar Layanan** – melihat 29 layanan beserta harga dan kategorinya.
2. **Booking Baru** – memasukkan nama klien, memilih layanan, menentukan tanggal dan jadwal, kemudian melakukan pembayaran.
3. **Cek Jadwal** – melihat jadwal yang sudah terisi dan memeriksa ketersediaan pada tanggal tertentu.
4. **Daftar Booking** – menampilkan seluruh data booking.
5. **Cari Booking** – mencari booking berdasarkan nama klien.
6. **Ubah Status Booking** – mengubah status booking aktif menjadi selesai atau batal.
7. **Rekap Pendapatan** – melihat pendapatan keseluruhan dan berdasarkan kategori.
0. **Keluar** – menyimpan data dan menutup program.

Program memeriksa validitas tanggal dan bentrok jadwal. Booking foto menggunakan pilihan sesi, sedangkan layanan video dan live menggunakan jadwal seharian. Layanan desain menggunakan tanggal deadline. Program juga menghitung diskon berdasarkan harga dan memberikan diskon tambahan untuk booking pada bulan Desember.

## Penyimpanan Data

Data booking disimpan dalam file biner bernama `data_booking.dat` di folder kerja program. Data dibaca saat program dibuka dan disimpan kembali setelah booking atau perubahan status, sehingga data tetap tersedia ketika program dijalankan kembali.

**Catatan:** Jangan menghapus atau memindahkan `data_booking.dat` jika ingin mempertahankan data booking yang sudah tersimpan.
