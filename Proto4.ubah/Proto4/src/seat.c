#include <stdio.h>
#include <string.h>
#include "common.h"
#include "seat.h"

void inisialisasi_data(Data *d)
{
    int k;
    int h;
    int b;
    int c;

    for (k = 0; k < JUMLAH_KATEGORI; k++)
    {
        strcpy(d->kategori[k].nama, NAMA_AWAL[k]);
        d->kategori[k].harga = HARGA_AWAL[k];

        /* [M9 - Nested loop] Mengosongkan denah kursi 4x5 untuk setiap hari */
        for (h = 0; h < JUMLAH_HARI; h++)
        {
            for (b = 0; b < BARIS_KURSI; b++)
            {
                for (c = 0; c < KOLOM_KURSI; c++)
                {
                    d->kategori[k].denah[h].kursi[b][c] = SEAT_KOSONG;
                }
            }
        }
    }

    d->jumlah_transaksi = 0;
    d->kode_berikutnya  = 1001;
}

/* [M9 - Nested loop pada Array 2D] Menghitung kursi kosong atau terjual */
int hitung_kursi(const Data *d, int k, int h, int status)
{
    int b;
    int c;
    int total = 0;

    for (b = 0; b < BARIS_KURSI; b++)
    {
        for (c = 0; c < KOLOM_KURSI; c++)
        {
            if (d->kategori[k].denah[h].kursi[b][c] == status)
            {
                total++;
            }
        }
    }
    return total;
}

/* [M3 - Pembagian & Modulo] Mengubah nomor kursi 1-20 menjadi indeks [baris][kolom] */
int cek_kursi_kosong(const Data *d, int k, int h, int nomor)
{
    int baris = (nomor - 1) / KOLOM_KURSI;
    int kolom = (nomor - 1) % KOLOM_KURSI;
    return d->kategori[k].denah[h].kursi[baris][kolom] == SEAT_KOSONG;
}

void ubah_status_kursi(Data *d, int k, int h, int nomor, int status)
{
    int baris = (nomor - 1) / KOLOM_KURSI;
    int kolom = (nomor - 1) % KOLOM_KURSI;
    d->kategori[k].denah[h].kursi[baris][kolom] = status;
}

void lepas_kursi(Data *d, const Transaksi *t)
{
    int i;
    for (i = 0; i < t->jumlah; i++)
    {
        ubah_status_kursi(d, t->kategori, t->hari, t->nomor_kursi[i], SEAT_KOSONG);
    }
}

void tampilkan_kategori(const Data *d)
{
    int k;
    int sisa_sabtu;
    int sisa_minggu;

    printf("\n");
    tampilkan_garis('=', 74);
    printf("   DAFTAR KATEGORI & HARGA TIKET - %s\n", NAMA_KONSER);
    tampilkan_garis('=', 74);
    printf("%-4s %-14s %-15s %-12s %-12s %-10s\n",
           "No", "Kategori", "Harga", "Sisa Sabtu", "Sisa Minggu", "Status");
    tampilkan_garis('-', 74);

    for (k = 0; k < JUMLAH_KATEGORI; k++)
    {
        sisa_sabtu  = hitung_kursi(d, k, 0, SEAT_KOSONG);
        sisa_minggu = hitung_kursi(d, k, 1, SEAT_KOSONG);

        printf("%-4d %-14s Rp %-12.0f %-12d %-12d %-10s\n",
               k + 1,
               d->kategori[k].nama,
               d->kategori[k].harga,
               sisa_sabtu,
               sisa_minggu,
               (sisa_sabtu + sisa_minggu > 0) ? "Tersedia" : "HABIS");
    }

    tampilkan_garis('=', 74);
    printf("Catatan: Harga belum termasuk pajak %.0f%% & biaya layanan Rp %.0f/tiket.\n",
           TARIF_PAJAK * 100.0, BIAYA_ADMIN_PER_TIKET);
}

/* [M6 & M9 - Nested loop tabel] Denah kursi berbingkai yang rapi */
void tampilkan_denah(const Data *d, int k, int h)
{
    int b;
    int c;
    int nomor;
    int tersedia = hitung_kursi(d, k, h, SEAT_KOSONG);
    int terjual  = hitung_kursi(d, k, h, SEAT_TERJUAL);

    printf("\n");
    tampilkan_garis('=', 52);
    printf(" DENAH KURSI : %s - %s\n", d->kategori[k].nama, NAMA_HARI[h]);
    printf(" JADWAL      : %s\n", TANGGAL_HARI[h]);
    tampilkan_garis('=', 52);
    printf("           [      PANGGUNG / STAGE      ]\n");
    tampilkan_garis('-', 52);

    for (b = 0; b < BARIS_KURSI; b++)
    {
        printf(" Baris %d  |", b + 1);
        for (c = 0; c < KOLOM_KURSI; c++)
        {
            nomor = b * KOLOM_KURSI + c + 1;
            if (d->kategori[k].denah[h].kursi[b][c] == SEAT_KOSONG)
            {
                printf("  [ %02d ]", nomor);
            }
            else
            {
                printf("  [ XX ]");
            }
        }
        printf("\n");
    }

    tampilkan_garis('-', 52);
    printf("Keterangan : [ 01 ] = Tersedia  |  [ XX ] = Terjual\n");
    printf("Status     : Tersedia %d kursi  |  Terjual %d kursi\n", tersedia, terjual);
    tampilkan_garis('=', 52);
}

int pilih_hari(const char prompt[])
{
    int h;
    for (h = 0; h < JUMLAH_HARI; h++)
    {
        printf(" %d. %s\n", h + 1, TANGGAL_HARI[h]);
    }
    return baca_int(prompt, 1, JUMLAH_HARI) - 1;
}