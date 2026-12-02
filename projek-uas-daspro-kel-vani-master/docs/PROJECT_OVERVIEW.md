# Project Overview TiketKonser

Dokumen ini menjelaskan struktur proyek, pembagian modul, dan cara menjalankan kerangka
kode. Untuk daftar kebutuhan dan aturan bisnis, lihat `PRD.md`.

## 1. Ringkasan

TiketKonser adalah proyek UAS Dasar Pemrograman berupa aplikasi konsol berbahasa C untuk
mencatat penjualan tiket konser. Program menyimpan data event dan transaksi di file teks,
menghitung total bayar dengan diskon bertingkat, serta menyusun laporan penjualan per
event dan per kategori. Seluruh kode ditulis dengan C11 dan hanya memakai pustaka standar,
sehingga bisa dikompilasi di Windows dengan gcc tanpa dependensi tambahan.

## 2. Modul

| Modul | File | Tanggung jawab | PIC |
|---|---|---|---|
| Menu dan integrasi | `src/main.c`, `src/menu.c`, `include/menu.h`, `Makefile` | titik masuk program, siklus menu, routing pilihan, utilitas nama kategori dan pembersihan buffer | Anggota 1 |
| Event | `src/event.c`, `include/event.h` | daftar event, pencarian event, sisa stok per kategori, data bawaan | Anggota 2 |
| Transaksi | `src/transaksi.c`, `include/transaksi.h` | input penjualan, validasi, perhitungan total dan diskon, daftar transaksi | Anggota 3 |
| Laporan | `src/laporan.c`, `include/laporan.h` | pencarian, pengurutan, matriks rekap penjualan | Anggota 4 |
| Penyimpanan | `src/storage.c`, `include/storage.h`, `tests/test_dasar.c` | baca dan tulis file teks, penanganan baris rusak, pengujian dasar | Anggota 5 |

`include/common.h` bukan milik satu modul. Berkas itu kontrak bersama yang dibekukan oleh
ketua sebelum modul diisi, sedangkan isinya (struct `Event` dan `Tiket`) menjadi tanggung
jawab Anggota 2 sesuai matriks keterlacakan di `PRD.md`.

## 3. Dependensi Antar Modul

```mermaid
flowchart TD
    main[main.c] --> menu[menu.c]
    menu --> event[event.c]
    menu --> transaksi[transaksi.c]
    menu --> laporan[laporan.c]
    menu --> storage[storage.c]
    event --> common[common.h]
    transaksi --> common
    laporan --> common
    storage --> common
    main --> common
    menu --> common
```

`main.c` memegang definisi array global `daftarEvent`, `daftarTiket`, `jumlahEvent`, dan
`jumlahTiket` yang dideklarasikan `extern` di `common.h`. Tidak ada modul yang boleh
mendefinisikan ulang variabel itu.

## 4. Struktur Folder

```
plan-projek-uas-daspro-kel-vani/
├── Makefile
├── README.md
├── tiketkonser.exe
├── data/
│   ├── event.txt
│   └── tiket.txt          (muncul setelah simpan pertama)
├── docs/
│   ├── PRD.md
│   ├── PROJECT_OVERVIEW.md
│   └── PEMBAGIAN_TUGAS.md
├── include/
│   ├── common.h
│   ├── event.h
│   ├── laporan.h
│   ├── menu.h
│   ├── storage.h
│   └── transaksi.h
└── src/
    ├── main.c
    ├── menu.c
    ├── event.c
    ├── transaksi.c
    ├── laporan.c
    └── storage.c
```

## 5. Alur Data Saat Program Berjalan

1. `main` memanggil `muatEvent`, yang membaca `data/event.txt`. Jika file tidak ada,
   `inisialisasiEvent` mengisi tiga event bawaan di memori.
2. `main` memanggil `muatTiket`, yang membaca `data/tiket.txt`. Jika file belum ada,
   `jumlahTiket` tetap 0.
3. `jalankanMenu` menampilkan menu dan mengarahkan pilihan ke modul yang sesuai.
4. Setiap transaksi baru hanya mengubah `daftarTiket` dan `jumlahTiket` di memori.
   File tidak disentuh selama loop menu berjalan.
5. Petugas memilih 0. `main` memanggil `simpanEvent` dan `simpanTiket`, yang menulis
   ulang `data/event.txt` dan `data/tiket.txt` dari isi memori.

File yang dibaca: `data/event.txt`, `data/tiket.txt`. File yang ditulis: keduanya, dengan
nama sama. Stok tidak pernah ditulis ke file karena selalu dihitung ulang dari kapasitas
dikurangi tiket terjual.

## 6. Contoh Tracing `hitungTotal`

Kasus: event `EV01` (Konser Senja), kategori Reguler dengan harga 250000, jumlah 6 tiket.

| Langkah | Pernyataan | `jumlah` | `harga` | `subtotal` | `persen` | `total` |
|---|---|---|---|---|---|---|
| 1 | baca `t->jumlah` | 6 | - | - | - | - |
| 2 | baca `harga = harga[kategori]` | 6 | 250000.00 | - | - | - |
| 3 | `subtotal = jumlah * harga` | 6 | 250000.00 | 1500000.00 | - | - |
| 4 | uji `jumlah >= 5` | 6 | 250000.00 | 1500000.00 | - | - |
| 5 | kondisi benar, `persen = 10` | 6 | 250000.00 | 1500000.00 | 10 | - |
| 6 | `potongan = subtotal * persen / 100` | 6 | 250000.00 | 1500000.00 | 10 | - |
| 7 | `total = subtotal - potongan` | 6 | 250000.00 | 1500000.00 | 10 | 1350000.00 |

Nilai antara yang perlu dicatat saat latihan tracing: subtotal 1500000.00, potongan
150000.00, total 1350000.00. Kalau jumlah diubah menjadi 3, langkah 4 bernilai salah,
`persen` menjadi 5, potongan 37500.00, dan total 712500.00.

## 7. Cara Build dan Run

Prasyarat: gcc dan GNU Make tersedia di PATH.

```bash
make
make run
```

Perintah gcc langsung, dipakai jika `make` tidak tersedia:

```bash
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/*.c -o tiketkonser.exe
./tiketkonser.exe
```

Membersihkan hasil build:

```bash
make clean
```

## 8. Status Kerangka

| Bagian | Status |
|---|---|
| `main.c` dan siklus menu | sudah jalan |
| Baca input dan validasi pilihan menu | sudah jalan |
| Routing pilihan ke setiap modul | sudah jalan |
| `namaKategori` dan `bersihkanBuffer` | sudah jalan |
| `src/event.c` | masih stub |
| `src/transaksi.c` | masih stub |
| `src/laporan.c` | masih stub |
| `src/storage.c` | masih stub |

Stub mencetak `(belum diimplementasikan)` dan mengembalikan 0, sehingga program sudah
bisa dikompilasi dan dijalankan sebelum modul diisi. Karena `simpanEvent` dan
`simpanTiket` masih mengembalikan 0, program saat ini berakhir dengan pesan
`Gagal menyimpan sebagian data. Terima kasih.` Pesan itu hilang begitu modul penyimpanan
selesai.

## 9. Dokumen Lain

- [PRD](PRD.md) untuk kebutuhan fungsional, aturan validasi, dan matriks keterlacakan.
- [Pembagian Tugas](PEMBAGIAN_TUGAS.md) untuk kontrak antarmuka dan urutan integrasi.
