# Pembagian Tugas TiketKonser

Dokumen ini mengikat lima anggota kelompok pada satu modul berkas masing-masing. Nama asli
anggota diisi pada kolom yang disediakan.

## 1. Prinsip Kerja

Satu orang memegang satu berkas modul, sehingga konflik suntingan jarang terjadi. Kontrak
antarmuka di header sudah dibekukan sebelum kode diisi, jadi setiap anggota bisa bekerja
paralel tanpa menunggu modul lain selesai. Berkas milik orang lain tidak disunting sendiri.
Perubahan header hanya lewat ketua, yang juga mengintegrasikan hasil kelima modul di akhir.

## 2. Pembagian Anggota

| Anggota | Nama asli | Peran | File | Fungsi yang diimplementasikan | Materi | Kriteria selesai |
|---|---|---|---|---|---|---|
| Anggota 1 |  | Ketua dan integrator | `src/main.c`, `src/menu.c`, `include/menu.h`, `Makefile`, `README.md` | `main`, `tampilkanMenu`, `jalankanMenu`, `bersihkanBuffer`, `namaKategori` | P1, P4 (`switch`), P5 | program kompilasi tanpa warning, menu 0-8 merutekan ke semua modul, integrasi akhir |
| Anggota 2 |  | Modul event | `src/event.c`, `include/event.h` | `inisialisasiEvent`, `tampilkanDaftarEvent`, `cariEvent`, `stokTersisa`, `tampilkanKategori` | P2, T9 array satu dimensi, T9 struct dan typedef | daftar event tampil dengan stok yang benar |
| Anggota 3 |  | Modul transaksi | `src/transaksi.c`, `include/transaksi.h` | `beliTiket`, `tampilkanSemuaTiket`, `hitungTotal`, `validasiJumlah`, `diskonPersen` | P3, P4 (`else-if` bertingkat), P7 struk, T9 pointer | total dan diskon sesuai aturan bisnis, validasi V-03 sampai V-06 lulus TC |
| Anggota 4 |  | Modul laporan | `src/laporan.c`, `include/laporan.h` | `cariTiket`, `urutkanTiket`, `laporanPenjualan`, `urutTotalDesc`, `urutNamaAsc`, `urutKodeAsc`, `cariNamaSequential`, `cariKodeBinary`, `isiRekap` | P7 perulangan bersarang, T9 array dua dimensi, T9 searching dan sorting, T9 pointer `swap` | TC-08 dan TC-09 lulus, laporan benar |
| Anggota 5 |  | Modul penyimpanan | `src/storage.c`, `include/storage.h`, `tests/test_dasar.c` (dibuat pada Tahap 4) | `muatEvent`, `muatTiket`, `simpanEvent`, `simpanTiket`, ditambah berkas `tests/test_dasar.c` | T9 string, pointer, file teks, penanganan galat, pengujian dasar | TC-10 lulus, data bertahan setelah program ditutup dan dibuka |

## 3. Kontrak Antarmuka

Fungsi di luar daftar ini tidak boleh ditambah tanpa kesepakatan tim. Jika satu modul butuh
fungsi bantu, fungsi itu dibuat `static` di dalam berkasnya sendiri.

`include/common.h`, dipakai semua modul:

```c
typedef struct {
    char id[PANJANG_KODE];
    char nama[PANJANG_NAMA];
    char tanggal[PANJANG_TANGGAL];
    char lokasi[PANJANG_LOKASI];
    float harga[JUMLAH_KATEGORI];
    int kapasitas[JUMLAH_KATEGORI];
} Event;

typedef struct {
    char kode[PANJANG_KODE];
    char idEvent[PANJANG_KODE];
    char namaPembeli[PANJANG_NAMA];
    int kategori;
    int jumlah;
    float total;
} Tiket;

extern Event daftarEvent[MAX_EVENT];
extern int jumlahEvent;
extern Tiket daftarTiket[MAX_TIKET];
extern int jumlahTiket;

const char *namaKategori(int kategori);
void bersihkanBuffer(void);
```

`include/menu.h`, Anggota 1:

```c
void tampilkanMenu(void);
void jalankanMenu(void);
```

`include/event.h`, Anggota 2:

```c
void inisialisasiEvent(void);
void tampilkanDaftarEvent(void);
int  cariEvent(const char *id);
int  stokTersisa(int indexEvent, int kategori);
void tampilkanKategori(int indexEvent);
```

`include/transaksi.h`, Anggota 3:

```c
void  beliTiket(void);
void  tampilkanSemuaTiket(void);
void  hitungTotal(Tiket *t);
int   validasiJumlah(int jumlah);
float diskonPersen(int jumlah);
```

`include/laporan.h`, Anggota 4:

```c
void cariTiket(void);
void urutkanTiket(void);
void laporanPenjualan(void);

void urutTotalDesc(Tiket *a, int n);
void urutNamaAsc(Tiket *a, int n);
void urutKodeAsc(Tiket *a, int n);

int cariNamaSequential(const Tiket *a, int n, const char *nama);
int cariKodeBinary(const Tiket *a, int n, const char *kode);

void isiRekap(int rekap[MAX_EVENT][JUMLAH_KATEGORI],
              float omzet[MAX_EVENT][JUMLAH_KATEGORI]);
```

`include/storage.h`, Anggota 5:

```c
int muatEvent(void);
int muatTiket(void);
int simpanEvent(void);
int simpanTiket(void);
```

## 4. Urutan Integrasi

Integrasi dikerjakan bertahap dengan gerbang yang harus lulus sebelum tahap berikutnya
dimulai.

| Tahap | Pekerjaan | Gerbang |
|---|---|---|
| 1 | seluruh header dan kerangka `main.c` serta `menu.c` | `make` sukses tanpa warning |
| 2 | `event.c` lalu `transaksi.c` | beli tiket berhasil dan total benar |
| 3 | `laporan.c` | laporan, pencarian, dan pengurutan berjalan |
| 4 | `storage.c` dan `tests/test_dasar.c` | data tetap ada setelah program ditutup |

## 5. Aturan Kolaborasi

Satu berkas satu pemilik. Perubahan header diajukan ke ketua, bukan disunting langsung.
Setiap modul diuji manual pemiliknya sebelum diserahkan ke ketua. Pesan galat yang tampil
mengikuti tabel validasi V-01 sampai V-08 di `PRD.md`. Anggota yang menemukan bug di modul
lain melaporkannya ke pemilik modul, tidak memperbaikinya sendiri.

## 6. Ringkasan Materi per Anggota

| Materi | Anggota |
|---|---|
| P1 Struktur program C | 1 |
| P2 Input/output, variabel, tipe data | 2 |
| P3 Operator, ekspresi, konversi, tracing | 3 |
| P4 Percabangan | 1, 3 |
| P5 Perulangan | 1, 2 |
| P7 Perulangan bersarang | 3, 4 |
| T9 Array satu dimensi | 2, 3 |
| T9 Array dua dimensi | 4 |
| T9 Karakter dan string | 4, 5 |
| T9 Pointer dan parameter alamat | 3, 4 |
| T9 struct, typedef, array of struct | 2 |
| T9 Searching dan sorting | 4 |
| T9 File teks, persistensi, error, pengujian dasar | 5 |

## 7. Catatan

Kolom nama asli pada tabel bagian 2 disediakan untuk diisi saat dokumen diserahkan. Beban
tiap anggota berkisar 4 sampai 9 fungsi, dengan Anggota 4 paling banyak karena modul
laporan memuat pencarian dan pengurutan sekaligus. Ketua menanggung integrasi, jadi
sebaiknya anggota 1 tidak mengambil modul tambahan.
