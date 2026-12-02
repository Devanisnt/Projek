# TiketKonser

Aplikasi konsol berbahasa C untuk mencatat penjualan tiket konser di loket. Petugas
memilih event, mengisi nama pembeli, memilih kategori tiket, lalu program menghitung total
bayar dengan diskon bertingkat. Data event dan transaksi disimpan di file teks, sehingga
masih ada setelah program ditutup. Proyek ini dikerjakan sebagai UAS Dasar Pemrograman
semester 1.

## Daftar Isi

- [Fitur](#fitur)
- [Teknologi](#teknologi)
- [Prasyarat](#prasyarat)
- [Mulai Cepat](#mulai-cepat)
- [Perintah Build](#perintah-build)
- [Struktur Folder](#struktur-folder)
- [Cara Kerja Program](#cara-kerja-program)
- [Format Data](#format-data)
- [Pengujian](#pengujian)
- [Troubleshooting](#troubleshooting)
- [Tim](#tim)
- [Dokumen Tambahan](#dokumen-tambahan)

## Fitur

1. Daftar konser beserta harga dan sisa stok tiap kategori (VIP, Reguler, Ekonomi).
2. Penjualan tiket dengan validasi input dan perhitungan total otomatis.
3. Daftar seluruh transaksi yang tercatat di memori.
4. Pencarian transaksi berdasarkan nama pembeli dan berdasarkan kode tiket.
5. Pengurutan transaksi menurut total menurun, nama menaik, atau kode menaik.
6. Laporan penjualan per event dan per kategori beserta total keseluruhan.
7. Penyimpanan data ke `data/event.txt` dan `data/tiket.txt`.
8. Keluar dari menu dengan penyimpanan otomatis.

## Teknologi

- **Bahasa**: C11
- **Kompilator**: gcc (diuji pada gcc 16.2.0, MSYS2 UCRT64)
- **Build**: GNU Make 4.4.1
- **Pustaka**: hanya pustaka standar C, tanpa dependensi eksternal
- **Penyimpanan**: file teks dengan pemisah `|`

## Prasyarat

- gcc yang mendukung `-std=c11`
- GNU Make (opsional, ada jalur gcc langsung di bawah)
- Terminal yang mendukung karakter ASCII

Cek ketersediaan alat:

```bash
gcc --version
make --version
```

## Mulai Cepat

```bash
git clone <url-repo> plan-projek-uas-daspro-kel-vani
cd plan-projek-uas-daspro-kel-vani
make
make run
```

Setelah menu tampil, tekan `1` untuk melihat daftar konser dan `0` untuk keluar. Program
menyimpan data sebelum berhenti.

Tanpa Make:

```bash
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/*.c -o tiketkonser.exe
./tiketkonser.exe
```

## Perintah Build

| Perintah | Fungsi |
|---|---|
| `make` | mengompilasi seluruh berkas sumber menjadi `tiketkonser.exe` |
| `make run` | build lalu langsung menjalankan program |
| `make clean` | menghapus `tiketkonser.exe` |

Berkas `data/event.txt` sudah tersedia sebagai data awal berisi tiga event. Berkas
`data/tiket.txt` belum ada dan baru terbentuk saat penyimpanan pertama berhasil.

## Struktur Folder

```
plan-projek-uas-daspro-kel-vani/
├── Makefile
├── README.md
├── tiketkonser.exe
├── data/
│   ├── event.txt
│   └── tiket.txt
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

Enam berkas sumber dipisah menurut modul fitur. `common.h` memuat struct `Event` dan
`Tiket` beserta konstanta, jadi semua modul menyalin kontrak dari satu tempat.

## Cara Kerja Program

1. `main` memuat event dari `data/event.txt`. Jika file tidak ada, tiga event bawaan
   dipakai.
2. `main` memuat transaksi dari `data/tiket.txt`. Jika file belum ada, daftar kosong.
3. `jalankanMenu` menampilkan menu 0 sampai 8 dan mengarahkan pilihan ke modul terkait.
4. Transaksi baru hanya mengubah isi memori, file tidak ditulis di tengah sesi.
5. Saat petugas memilih 0, `main` menulis ulang kedua file dari isi memori.

Sisa stok tidak pernah disimpan di file. Nilainya dihitung saat runtime dengan
mengurangkan jumlah tiket terjual dari kapasitas kategori.

## Format Data

`data/event.txt`, 10 kolom, pemisah `|`, tanpa baris header:

```
EV01|Konser Senja|2026-12-12|Bandung|350000|250000|150000|150|500|800
```

Urutan kolom: id, nama, tanggal, lokasi, harga VIP, harga Reguler, harga Ekonomi,
kapasitas VIP, kapasitas Reguler, kapasitas Ekonomi.

`data/tiket.txt`, 6 kolom, pemisah `|`, tanpa baris header:

```
TK0001|EV02|Rina Andini|1|4|1140000.00
```

Urutan kolom: kode, id event, nama pembeli, kategori (0-2), jumlah, total bayar.

## Pengujian

Belum ada test otomatis pada kerangka ini. Berkas `tests/test_dasar.c` disiapkan untuk
Anggota 5 dan berisi pemeriksaan `assert` terhadap fungsi penyimpanan; berkas itu baru
ditulis saat modul penyimpanan selesai, karena test terhadap stub hanya akan gagal.

Sementara ini pengujian dilakukan manual lewat menu, mengikuti tabel TC-01 sampai TC-10
di `docs/PRD.md`.

## Troubleshooting

**`make` tidak dikenali.** Pakai perintah gcc langsung seperti pada bagian Mulai Cepat,
atau pasang Make lewat MSYS2: `pacman -S make`.

**Pesan `Gagal menyimpan sebagian data`.** Muncul selama `storage.c` masih stub, karena
`simpanEvent` dan `simpanTiket` mengembalikan 0. Pesan hilang setelah modul penyimpanan
selesai.

**`Data event tidak ditemukan, memakai data bawaan`.** Program dijalankan dari folder lain
sehingga path relatif `data/event.txt` tidak ketemu. Jalankan `tiketkonser.exe` dari akar
proyek.

**Karakter aneh di konsol Windows.** Keluaran sengaja dibatasi pada ASCII. Jangan
menambahkan warna ANSI atau karakter non-ASCII pada `printf`.

## Tim

| Anggota | Peran | Modul |
|---|---|---|
| Anggota 1 | Ketua dan integrator | `src/main.c`, `src/menu.c` |
| Anggota 2 | Modul event | `src/event.c` |
| Anggota 3 | Modul transaksi | `src/transaksi.c` |
| Anggota 4 | Modul laporan | `src/laporan.c` |
| Anggota 5 | Modul penyimpanan | `src/storage.c` |

## Dokumen Tambahan

- [PRD](docs/PRD.md): kebutuhan fungsional, aturan validasi, matriks keterlacakan materi. Versi cetak: [PRD.pdf](docs/PRD.pdf).
- [Project Overview](docs/PROJECT_OVERVIEW.md): struktur modul dan contoh tracing. Versi cetak: [PROJECT_OVERVIEW.pdf](docs/PROJECT_OVERVIEW.pdf).
- [Pembagian Tugas](docs/PEMBAGIAN_TUGAS.md): kontrak antarmuka dan urutan integrasi. Versi cetak: [PEMBAGIAN_TUGAS.pdf](docs/PEMBAGIAN_TUGAS.pdf).

PDF dibangun dari markdown dengan `python tools/md2pdf.py docs/NAMA.md docs/NAMA.pdf`, memakai Times New Roman 12 untuk isi dan 14 untuk judul.
