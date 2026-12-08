#ifndef COMMON_H
#define COMMON_H

/* ===================== KONSTANTA PROGRAM ===================== */

#define JUMLAH_HARI          2     /* konser berlangsung 2 hari              */
#define JUMLAH_KATEGORI      5     /* VIP Pink, Blue, Purple, Yellow, Green  */
#define BARIS_KURSI          4     /* 4 baris per kategori                   */
#define KOLOM_KURSI          5     /* 5 kursi per baris (total 20 kursi)     */
#define TOTAL_KURSI          (BARIS_KURSI * KOLOM_KURSI)
#define MAX_TRANSAKSI        100
#define MAKS_TIKET           4     /* batas tiket per KTP per hari           */
#define MAX_NAMA             40
#define MAX_NAMA_KATEGORI    16
#define MAX_HP               16
#define LEBAR_BARIS          100
#define USIA_MINIMAL         17

/* [M2 - const] Deklarasi konstanta global (nilainya ada di src/common.c) */
extern const double TARIF_PAJAK;
extern const double DISKON_MEMBER;
extern const double BIAYA_ADMIN_PER_TIKET;

extern const char NAMA_KONSER[];
extern const char LOKASI_KONSER[];
extern const char JAM_PINTU[];
extern const char JAM_MULAI[];

extern const char   NAMA_HARI[JUMLAH_HARI][16];
extern const char   TANGGAL_HARI[JUMLAH_HARI][32];
extern const char   NAMA_AWAL[JUMLAH_KATEGORI][MAX_NAMA_KATEGORI];
extern const double HARGA_AWAL[JUMLAH_KATEGORI];

/* [M4 - enum] Nama konstanta untuk menu dan status */
enum MenuUtama
{
    MU_KELUAR = 0,
    MU_INFO,
    MU_KATEGORI,
    MU_SEAT,
    MU_BOOKING,
    MU_CETAK,
    MU_RIWAYAT,
    MU_BATAL,
    MU_PEMBELI,
    MU_STATISTIK
};

enum StatusSeat { SEAT_KOSONG = 0, SEAT_TERJUAL };
enum StatusTrx  { TRX_AKTIF = 0, TRX_BATAL };

/* ===================== STRUKTUR DATA ===================== */

/* [M9 - Array 2D] Denah kursi 4 baris x 5 kolom untuk satu hari */
typedef struct
{
    int kursi[BARIS_KURSI][KOLOM_KURSI];
} DenahSeat;

typedef struct
{
    char      nama[MAX_NAMA_KATEGORI];
    double    harga;
    DenahSeat denah[JUMLAH_HARI];
} Kategori;

typedef struct
{
    int    kode;
    char   nama[MAX_NAMA];
    char   ktp[17];
    int    umur;
    char   hp[MAX_HP];
    int    kategori;
    int    hari;
    int    jumlah;
    int    nomor_kursi[MAKS_TIKET];   /* menyimpan nomor kursi 1-20 */
    double harga_satuan;
    double subtotal;
    double diskon;
    double pajak;
    double biaya_admin;
    double total;
    int    status;
} Transaksi;

/* Seluruh data dibungkus dalam satu struct untuk dilewatkan lewat pointer [M11] */
typedef struct
{
    Kategori  kategori[JUMLAH_KATEGORI];
    Transaksi transaksi[MAX_TRANSAKSI];
    int       jumlah_transaksi;
    int       kode_berikutnya;
} Data;

/* ===================== PROTOTYPE UTILITAS ===================== */

void bersihkan_buffer(void);
void baca_baris(const char prompt[], char buf[], int ukuran);
int  baca_int(const char prompt[], int min, int max);
void baca_teks(const char prompt[], char tujuan[], int maks_panjang);
int  bandingkan_teks(const char a[], const char b[]);
int  mengandung_kata(const char teks[], const char kata[]);
int  hanya_digit(const char s[]);
void tampilkan_garis(char simbol, int panjang);

#endif