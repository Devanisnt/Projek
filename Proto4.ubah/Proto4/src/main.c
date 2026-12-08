#include <stdio.h>
#include <string.h>
#include "common.h"
#include "seat.h"
#include "transaksi.h"
#include "laporan.h"

#define NAMA_MANAJER       "manajer"
#define PASSWORD_MANAJER   "nctdream2026"
#define MAKS_COBA_LOGIN    3

static void tampilkan_judul(const char subjudul[])
{
    (void) subjudul;   /* subjudul sengaja tidak ditampilkan */

    printf("\n");
    tampilkan_garis('=', 52);
    printf("  SISTEM TIKET %s\n", NAMA_KONSER);
    tampilkan_garis('=', 52);
}

/* Mengembalikan 1 jika login berhasil, 0 jika gagal 3 kali */
static int login_manajer(void)
{
    char nama[LEBAR_BARIS];
    char password[LEBAR_BARIS];
    int  percobaan;

    printf("\n--- LOGIN MANAJER ---\n");

    for (percobaan = 1; percobaan <= MAKS_COBA_LOGIN; percobaan++)
    {
        baca_baris("Nama     : ", nama, LEBAR_BARIS);
        baca_baris("Password : ", password, LEBAR_BARIS);

        if (strcmp(nama, NAMA_MANAJER) == 0 && strcmp(password, PASSWORD_MANAJER) == 0)
        {
            printf("Login berhasil. Selamat datang, %s!\n", nama);
            return 1;
        }

        printf("Nama atau password salah. Sisa percobaan: %d\n",
               MAKS_COBA_LOGIN - percobaan);
    }

    printf("Login gagal. Kembali ke menu awal.\n");
    return 0;
}

/* Menu pembeli: menu nomor 1-7 */
static void menu_user(Data *d)
{
    int pilihan;
    int k;
    int h;

    do
    {
        tampilkan_judul("MENU USER");
        printf(" 1. Info konser\n");
        printf(" 2. Daftar kategori & harga tiket\n");
        printf(" 3. Lihat denah kursi\n");
        printf(" 4. Booking tiket\n");
        printf(" 5. Cetak ulang E-Tiket\n");
        printf(" 6. Riwayat transaksi saya (cek via KTP)\n");
        printf(" 7. Batalkan tiket\n");
        printf(" 0. Keluar\n");
        tampilkan_garis('-', 52);
        pilihan = baca_int("Pilih menu (0-7): ", MU_KELUAR, MU_BATAL);

        /* [M4 - switch + enum] */
        switch (pilihan)
        {
            case MU_INFO:
                tampilkan_info_konser();
                break;

            case MU_KATEGORI:
                tampilkan_kategori(d);
                break;

            case MU_SEAT:
                tampilkan_kategori(d);
                k = baca_int("\nLihat denah kategori nomor (0 = batal): ", 0, JUMLAH_KATEGORI) - 1;
                if (k >= 0)
                {
                    h = pilih_hari("Pilih hari konser (1-2): ");
                    tampilkan_denah(d, k, h);
                }
                break;

            case MU_BOOKING:
                proses_pemesanan(d);
                break;

            case MU_CETAK:
                menu_cetak_etiket(d);
                break;

            case MU_RIWAYAT:
                menu_riwayat_user(d);
                break;

            case MU_BATAL:
                proses_batal_tiket(d);
                break;

            default:
                break;
        }
    }
    while (pilihan != MU_KELUAR);
}

/* Menu manajer: data pembeli & statistik */
static void menu_manajer(const Data *d)
{
    int pilihan;

    do
    {
        tampilkan_judul("MENU MANAJER");
        printf(" 1. Data pembeli (cari & urutkan)\n");
        printf(" 2. Statistik penjualan tiket\n");
        printf(" 0. Keluar\n");
        tampilkan_garis('-', 52);
        pilihan = baca_int("Pilih menu (0-2): ", 0, 2);

        switch (pilihan)
        {
            case 1:
                menu_pembeli(d);
                break;

            case 2:
                tampilkan_statistik(d);
                break;

            default:
                break;
        }
    }
    while (pilihan != 0);
}

int main(void)
{
    Data data;
    int  peran;

    /* Data hanya disiapkan sekali, jadi transaksi user bisa dilihat manajer */
    inisialisasi_data(&data);

    do
    {
        tampilkan_judul("\t\t  WELCOME CZENNIE!");
        printf(" 1. CZENNIE ZONE\n");
        printf(" 2. PROMOTOR ZONE\n");
        printf(" 0. SELESAI\n");
        tampilkan_garis('-', 52);
        peran = baca_int("Pilih (0-2): ", 0, 2);

        switch (peran)
        {
            case 1:
                menu_user(&data);
                break;

            case 2:
                if (login_manajer())
                {
                    menu_manajer(&data);
                }
                break;

            default:
                printf("\nTerima kasih. Sampai jumpa di konser!\n");
                break;
        }
    }
    while (peran != 0);   /* [M5 - do-while] */

    return 0;
}