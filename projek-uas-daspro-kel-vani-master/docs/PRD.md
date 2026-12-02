# PRD TiketKonser

Dokumen kebutuhan produk untuk proyek UAS Dasar Pemrograman, program studi semester 1.
Acuan teknis: C11, kompilator gcc, tanpa library eksternal.

## 1. Ringkasan Produk

TiketKonser adalah aplikasi konsol berbahasa C yang dipakai petugas loket untuk mencatat
penjualan tiket konser. Petugas memilih event, mengisi nama pembeli, memilih kategori
tiket, lalu program menghitung total setelah diskon. Semua transaksi tersimpan di memori
selama program berjalan dan ditulis ke file teks saat petugas keluar, sehingga data tidak
hilang ketika program dibuka lagi.

## 2. Latar Belakang dan Masalah

Pencatatan tiket secara manual di buku catatan rawan salah hitung, terutama ketika satu
pembeli mengambil beberapa tiket sekaligus dengan harga kategori berbeda. Sisa stok per
kategori juga sulit dilacak karena jumlah terjual harus dihitung ulang setiap kali ada
pembeli baru. Laporan penjualan per event dan per kategori baru bisa dibuat setelah semua
nota direkap, sehingga makan waktu dan sering terlambat.

## 3. Tujuan dan Indikator

Tujuan produk:

1. Mencatat transaksi penjualan tiket beserta total bayar yang sudah dihitung program.
2. Menjaga agar jumlah tiket terjual tidak melampaui kapasitas tiap kategori.
3. Menyediakan laporan penjualan per event dan per kategori tanpa rekap manual.

Indikator keberhasilan:

- Satu transaksi tercatat kurang dari satu detik setelah input terakhir diketik.
- Data transaksi masih ada setelah program ditutup lalu dibuka kembali.
- Laporan per event per kategori menampilkan jumlah tiket dan omzet yang benar.

## 4. Aktor

Hanya ada satu aktor, yaitu Petugas Loket. Pembeli tidak memakai sistem, namanya hanya
dicatat sebagai bagian dari transaksi. Tidak ada proses login, tidak ada hak akses
berjenjang, dan tidak ada akun pengguna.

## 5. Ruang Lingkup

Sistem hanya menangani penjualan tiket di loket. Pembelian daring, pembayaran daring,
verifikasi pembayaran, dan refund tidak termasuk ruang lingkup.

## 6. Alur Utama

```mermaid
flowchart TD
    A[Mulai] --> B[Muat data event dan tiket]
    B --> C[Tampilkan menu 0-8]
    C --> D{Pilihan petugas}
    D -->|1| E[Lihat daftar konser]
    D -->|2| F[Beli tiket]
    D -->|3| G[Lihat semua transaksi]
    D -->|4| H[Cari tiket]
    D -->|5| I[Urutkan transaksi]
    D -->|6| J[Laporan penjualan]
    D -->|7| K[Simpan data]
    D -->|8| L[Muat data]
    E --> C
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    L --> C
    D -->|0| M[Keluar]
    M --> N[Simpan data otomatis]
    N --> O[Selesai]
```

## 7. Kebutuhan Fungsional

| ID | Nama | Deskripsi | Input | Output | Modul pemilik |
|---|---|---|---|---|---|
| FR-01 | Lihat daftar konser | Menampilkan seluruh event beserta harga dan sisa stok tiap kategori | tidak ada | tabel id, nama, tanggal, lokasi, harga dan stok per kategori | event |
| FR-02 | Beli tiket | Mencatat transaksi baru setelah validasi lolos | id event, nama pembeli, kategori 1-3, jumlah | kode tiket, rincian biaya, total bayar | transaksi |
| FR-03 | Lihat semua transaksi | Menampilkan seluruh transaksi di memori | tidak ada | tabel kode, event, pembeli, kategori, jumlah, total | transaksi |
| FR-04 | Cari tiket | Mencari transaksi berdasarkan nama pembeli atau kode tiket | nama persis (sequential) atau kode (binary) | data transaksi yang cocok atau pesan tidak ditemukan | laporan |
| FR-05 | Urutkan transaksi | Mengurutkan daftar transaksi dengan tiga kriteria | pilihan kriteria 1-3 | daftar transaksi terurut | laporan |
| FR-06 | Laporan penjualan | Menyusun matriks event kali kategori berisi jumlah tiket dan omzet, ditambah total keseluruhan | tidak ada | matriks rekap dan total | laporan |
| FR-07 | Simpan dan muat data | Menulis dan membaca file teks data event dan transaksi | tidak ada | status berhasil atau gagal | penyimpanan |
| FR-08 | Keluar | Menyimpan seluruh data lalu menghentikan program | pilihan 0 | pesan keluar dan data tersimpan | menu |

Pencarian nama memakai sequential search karena data tidak terurut berdasarkan nama.
Pencarian kode memakai binary search, sehingga array harus diurutkan kode lebih dulu
dengan `urutKodeAsc` sebelum `cariKodeBinary` dipanggil. Pengurutan total memakai bubble
sort menurun, sedangkan pengurutan nama dan kode memakai selection sort menaik.

## 8. Aturan Validasi

| ID | Aturan | Pesan jika gagal |
|---|---|---|
| V-01 | Pilihan menu harus angka 0 sampai 8 | `Input harus angka.` |
| V-02 | Id event harus terdaftar pada data event | `Event tidak ditemukan.` |
| V-03 | Nama pembeli 1 sampai 49 karakter dan tidak memuat karakter `\|` | `Nama pembeli tidak valid.` |
| V-04 | Kategori harus 1 sampai 3 | `Kategori tidak tersedia.` |
| V-05 | Jumlah 1 sampai 10 dan tidak melebihi stok kategori tersebut | `Jumlah tiket tidak valid atau stok tidak cukup.` |
| V-06 | Kode tiket unik, format `TK` diikuti 4 digit | kode bentrok dihitung gagal dan tidak disimpan |
| V-07 | Baris file rusak dilewati dan dihitung | muat tetap lanjut, jumlah baris rusak dilaporkan |
| V-08 | File data tidak ada | event bawaan dipakai, daftar transaksi kosong |

Validasi V-01 dijalankan menu sebelum cabang `switch`, dengan `scanf` yang mengembalikan
nilai selain 1 ditangani pembersihan buffer. Validasi V-05 dijalankan dua kali, pertama
memeriksa rentang 1 sampai 10, kedua membandingkan dengan stok melalui `stokTersisa`.
Validasi V-03 memakai `strlen` dan `strchr`.

## 9. Model Data

```c
#ifndef COMMON_H
#define COMMON_H

#define MAX_EVENT 3
#define MAX_TIKET 100
#define JUMLAH_KATEGORI 3
#define MAKS_TIKET_PER_TRANSAKSI 10
#define PANJANG_NAMA 50
#define PANJANG_KODE 8
#define PANJANG_TANGGAL 11
#define PANJANG_LOKASI 40

#define FILE_EVENT "data/event.txt"
#define FILE_TIKET "data/tiket.txt"

typedef struct {
    char id[PANJANG_KODE];          /* contoh: EV01 */
    char nama[PANJANG_NAMA];
    char tanggal[PANJANG_TANGGAL];  /* YYYY-MM-DD */
    char lokasi[PANJANG_LOKASI];
    float harga[JUMLAH_KATEGORI];   /* 0=VIP, 1=Reguler, 2=Ekonomi */
    int kapasitas[JUMLAH_KATEGORI];
} Event;

typedef struct {
    char kode[PANJANG_KODE];        /* contoh: TK0001 */
    char idEvent[PANJANG_KODE];
    char namaPembeli[PANJANG_NAMA];
    int kategori;                   /* 0..2 */
    int jumlah;
    float total;
} Tiket;

extern Event daftarEvent[MAX_EVENT];
extern int jumlahEvent;
extern Tiket daftarTiket[MAX_TIKET];
extern int jumlahTiket;

const char *namaKategori(int kategori);
void bersihkanBuffer(void);

#endif
```

Penjelasan field `Event`:

| Field | Tipe | Arti |
|---|---|---|
| `id` | `char[8]` | kode event, dipakai sebagai kunci pencarian dan penghubung ke transaksi |
| `nama` | `char[50]` | nama konser yang tampil di daftar dan laporan |
| `tanggal` | `char[11]` | tanggal pelaksanaan, format `YYYY-MM-DD` |
| `lokasi` | `char[40]` | kota atau venue pelaksanaan |
| `harga` | `float[3]` | harga per kategori, indeks 0 VIP, 1 Reguler, 2 Ekonomi |
| `kapasitas` | `int[3]` | kapasitas awal per kategori, tidak berubah saat penjualan |

Penjelasan field `Tiket`:

| Field | Tipe | Arti |
|---|---|---|
| `kode` | `char[8]` | kode transaksi `TK` diikuti 4 digit, unik |
| `idEvent` | `char[8]` | id event yang dibeli, dipakai saat merekap |
| `namaPembeli` | `char[50]` | nama pembeli, dipakai sequential search |
| `kategori` | `int` | 0 VIP, 1 Reguler, 2 Ekonomi |
| `jumlah` | `int` | banyak tiket dalam satu transaksi, maksimum 10 |
| `total` | `float` | total bayar setelah diskon, hasil `hitungTotal` |

Tiga bentuk struktur data dipakai bersamaan. `daftarEvent` dan `daftarTiket` adalah array
satu dimensi berisi struct, masing-masing bertipe `Event` dan `Tiket`. Rekap laporan
memakai matriks dua dimensi `rekap[MAX_EVENT][JUMLAH_KATEGORI]` untuk jumlah tiket dan
`omzet[MAX_EVENT][JUMLAH_KATEGORI]` untuk nilai rupiah. Kategori pada struct disimpan
sebagai indeks 0 sampai 2, sedangkan input petugas memakai angka 1 sampai 3, sehingga
konversi dilakukan di modul transaksi.

## 10. Format File Teks

`data/event.txt` memakai pemisah `|` dengan 10 kolom per baris dan tanpa baris header.

| Kolom | Isi | Contoh |
|---|---|---|
| 1 | id event | `EV01` |
| 2 | nama konser | `Konser Senja` |
| 3 | tanggal | `2026-12-12` |
| 4 | lokasi | `Bandung` |
| 5 | harga VIP | `350000` |
| 6 | harga Reguler | `250000` |
| 7 | harga Ekonomi | `150000` |
| 8 | kapasitas VIP | `150` |
| 9 | kapasitas Reguler | `500` |
| 10 | kapasitas Ekonomi | `800` |

Contoh baris yang sah:

```
EV01|Konser Senja|2026-12-12|Bandung|350000|250000|150000|150|500|800
```

`data/tiket.txt` memakai pemisah `|` dengan 6 kolom per baris dan tanpa baris header.

| Kolom | Isi | Contoh |
|---|---|---|
| 1 | kode tiket | `TK0001` |
| 2 | id event | `EV02` |
| 3 | nama pembeli | `Rina Andini` |
| 4 | kategori 0-2 | `1` |
| 5 | jumlah | `4` |
| 6 | total bayar, format `%.2f` | `1140000.00` |

Contoh dua baris yang sah:

```
TK0001|EV02|Rina Andini|1|4|1140000.00
TK0002|EV01|Budi Santoso|0|2|700000.00
```

Pembacaan baris memakai `sscanf` dengan penentu `%[^|]` untuk setiap kolom teks dan
`%f` atau `%d` untuk kolom angka. Hasil `sscanf` dibandingkan dengan jumlah kolom yang
diharapkan. Baris yang jumlah kolomnya kurang, hasil ubahnya gagal, atau memuat id event
yang tidak dikenal dihitung sebagai baris rusak lalu dilewati. Jika file tidak dapat
dibuka, `muatEvent` mengisi `daftarEvent` dengan data bawaan dan `muatTiket` mengosongkan
daftar. Stok tidak disimpan di file, melainkan dihitung saat runtime dari kapasitas
dikurangi jumlah tiket terjual.

## 11. Aturan Bisnis

Diskon dihitung bertingkat berdasarkan jumlah tiket dalam satu transaksi:

| Jumlah tiket | Diskon |
|---|---|
| 5 atau lebih | 10 persen |
| 3 sampai 4 | 5 persen |
| 1 sampai 2 | 0 persen |

Rumus total:

```
subtotal = jumlah * harga[kategori]
potongan = subtotal * persen / 100
total    = subtotal - potongan
```

Stok tersisa dihitung dengan menjumlahkan seluruh transaksi yang idEvent dan kategorinya
cocok, lalu mengurangkan hasilnya dari `kapasitas`. Kode tiket dibentuk dari
`jumlahTiket + 1` dengan format `TK%04d`, sehingga urut dan tidak bentrok selama data
dimuat utuh. Satu transaksi dibatasi maksimum 10 tiket.

Contoh hitung untuk event `EV01` kategori Reguler dengan jumlah 6 tiket: subtotal
1500000.00, potongan 150000.00, total 1350000.00. Angka yang sama dipakai pada contoh
tracing di `PROJECT_OVERVIEW.md` bagian 6.

## 12. Non-Fungsional

- Bahasa C standar C11, dikompilasi gcc dengan `-Wall -Wextra -pedantic`.
- Tanpa library eksternal, hanya pustaka standar C.
- Keluaran konsol ASCII, tanpa warna ANSI, agar aman di jendela Windows.
- Satu berkas executable `tiketkonser.exe`, dibangun lewat `Makefile`.
- Kapasitas memori maksimum 100 transaksi dan 3 event.
- Kode program dibagi menjadi enam berkas sumber dan enam header.

## 13. Matriks Keterlacakan Materi

| Materi | Realisasi di kode | File | Penanggung jawab |
|---|---|---|---|
| P1 Struktur program C | `main`, include, Makefile | `src/main.c`, `Makefile` | 1 |
| P2 Input/output, variabel, tipe data | `scanf`/`printf`, `int`/`float`/`char` | `src/menu.c`, `src/event.c` | 1, 2 |
| P3 Operator, ekspresi, konversi, tracing | `hitungTotal`, contoh tracing di overview | `src/transaksi.c` | 3 |
| P4 if/if-else/else-if/nested if/switch | `switch` menu, validasi stok, diskon bertingkat | `src/menu.c`, `src/transaksi.c` | 1, 3 |
| P5 Perulangan | `for` daftar, `do-while` menu dan validasi | `src/menu.c`, `src/event.c` | 1, 2 |
| P7 Perulangan bersarang | cetak matriks rekap, struk multi-item | `src/laporan.c`, `src/transaksi.c` | 3, 4 |
| T9 Array satu dimensi | `daftarEvent`, `daftarTiket` | `src/*.c` | 2, 3 |
| T9 Array dua dimensi | `rekap`, `omzet` event kali kategori | `src/laporan.c` | 4 |
| T9 Karakter dan string | `strcmp`, `strncpy`, `fgets`, `%[^|]` | `src/laporan.c`, `src/storage.c` | 4, 5 |
| T9 Pointer dan parameter alamat | `hitungTotal(Tiket *)`, `swap`, out-param pencarian | `src/transaksi.c`, `src/laporan.c` | 3, 4 |
| T9 struct, typedef, array of struct | `Event`, `Tiket`, `typedef struct` | `include/common.h` | 2 |
| T9 Searching dan sorting | sequential, bubble, selection, binary | `src/laporan.c` | 4 |
| T9 File teks, persistensi, error, pengujian dasar | `FILE` dan `fgets` di `storage.c`, `tests/test_dasar.c` | `src/storage.c` | 5 |
| QUIZ dan UTS | pekan penilaian, bukan materi baru, tidak punya realisasi kode sendiri | - | - |

## 14. Rencana Pengujian

| TC | Skenario | Langkah | Hasil yang diharapkan |
|---|---|---|---|
| TC-01 | Menu menerima non-angka | masukkan `abc` pada prompt pilihan | pesan `Input harus angka.` dan menu tampil lagi |
| TC-02 | Event tidak terdaftar | pilih 2, masukkan id `EV99` | pesan `Event tidak ditemukan.` dan transaksi tidak dibuat |
| TC-03 | Nama pembeli kosong | pilih 2, masukkan id valid, nama kosong | pesan `Nama pembeli tidak valid.` |
| TC-04 | Kategori di luar 1-3 | masukkan kategori `0` atau `4` | pesan `Kategori tidak tersedia.` |
| TC-05 | Jumlah di luar batas | masukkan jumlah `0` lalu `11` | pesan `Jumlah tiket tidak valid atau stok tidak cukup.` |
| TC-06 | Jumlah melebihi stok | beli tiket melebihi sisa stok kategori | pesan stok tidak cukup dan transaksi ditolak |
| TC-07 | Diskon 6 tiket | beli 6 tiket kategori Reguler EV01 | diskon 10 persen, total 1350000.00 |
| TC-08 | Sequential nama | cari `Budi Santoso` yang ada, lalu nama yang tidak ada | data ditemukan pada kasus pertama, pesan tidak ditemukan pada kasus kedua |
| TC-09 | Binary kode | cari `TK0001` yang ada, lalu `TK9999` | kode pertama ditemukan, kode kedua dilaporkan tidak ada |
| TC-10 | File hilang dan baris rusak | hapus `data/tiket.txt`, lalu tambahkan baris `rusak` | program memakai data bawaan, baris rusak dilewati tanpa keluar paksa |

## 15. Kriteria Selesai

- [ ] `make` menghasilkan `tiketkonser.exe` tanpa satu pun baris warning.
- [ ] Delapan kebutuhan fungsional FR-01 sampai FR-08 berjalan dari menu.
- [ ] Sepuluh kasus uji TC-01 sampai TC-10 lulus sesuai hasil yang diharapkan.
- [ ] File data terbaca ulang setelah program ditutup dan dibuka kembali.
- [ ] Matriks keterlacakan materi terisi penuh tanpa sel kosong.
