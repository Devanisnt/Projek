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
