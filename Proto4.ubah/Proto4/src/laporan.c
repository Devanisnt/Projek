#include <stdio.h>
#include <string.h>
#include "common.h"
#include "seat.h"
#include "transaksi.h"
#include "laporan.h"

/* [M7 - Rekursi] Menjumlahkan total pendapatan dari n transaksi aktif */
double jumlah_rekursif(const double data[], int n)
{
    if (n <= 0)
    {
        return 0.0;
    }
    return data[n - 1] + jumlah_rekursif(data, n - 1);
}

/* [M14 - Insertion Sort] Mengurutkan array indeks pembeli tanpa mengubah array asli */
void urutkan_indeks(const Data *d, int idx[], int n, int kriteria)
{
    int i;
    int j;
    int kunci;
    int geser;

    for (i = 1; i < n; i++)
    {
        kunci = idx[i];
        j = i - 1;

        while (j >= 0)
        {
            if (kriteria == 1)      /* Nama A-Z */
            {
                geser = bandingkan_teks(d->transaksi[idx[j]].nama, d->transaksi[kunci].nama) > 0;
            }
            else if (kriteria == 2) /* Total bayar terbesar */
            {
                geser = d->transaksi[idx[j]].total < d->transaksi[kunci].total;
            }
            else                    /* Kode booking terlama */
            {
                geser = d->transaksi[idx[j]].kode > d->transaksi[kunci].kode;
            }

            if (!geser)
            {
                break;
            }
            idx[j + 1] = idx[j];
            j--;
        }
        idx[j + 1] = kunci;
    }
}

void menu_riwayat_user(const Data *d)
{
    char ktp[17];
    int  i;
    int  ketemu = 0;

    baca_ktp("\nMasukkan No. KTP Anda: ", ktp);

    for (i = 0; i < d->jumlah_transaksi; i++)
    {
        if (strcmp(d->transaksi[i].ktp, ktp) == 0)
        {
            if (ketemu == 0)
            {
                tampilkan_header_transaksi();
            }
            tampilkan_baris_transaksi(d, i);
            ketemu++;
        }
    }

    if (ketemu == 0)
    {
        printf("Belum ada transaksi untuk KTP tersebut.\n");
    }
    else
    {
        tampilkan_garis('-', 78);
        printf("Total transaksi ditemukan: %d\n", ketemu);
    }
}

void menu_pembeli(const Data *d)
{
    int  idx[MAX_TRANSAKSI];
    int  n;
    int  i;
    int  pilihan;
    int  kriteria;
    char kata[LEBAR_BARIS];

    if (d->jumlah_transaksi == 0)
    {
        printf("\nBelum ada data pembeli.\n");
        return;
    }

    do
    {
        printf("\n--- DATA PEMBELI ---\n");
        printf(" 1. Tampilkan & urutkan pembeli\n");
        printf(" 2. Cari pembeli via Nama / KTP\n");
        printf(" 0. Kembali\n");
        pilihan = baca_int("Pilih (0-2): ", 0, 2);
        n = 0;

        if (pilihan == 1)
        {
            printf("Urutkan berdasarkan: 1. Nama A-Z | 2. Total Bayar Terbesar | 3. Kode Booking\n");
            kriteria = baca_int("Pilih (1-3): ", 1, 3);

            for (i = 0; i < d->jumlah_transaksi; i++)
            {
                idx[n++] = i;
            }
            urutkan_indeks(d, idx, n, kriteria);

            tampilkan_header_transaksi();
            for (i = 0; i < n; i++)
            {
                tampilkan_baris_transaksi(d, idx[i]);
            }
            tampilkan_garis('-', 78);
        }
        else if (pilihan == 2)
        {
            baca_baris("Masukkan kata kunci Nama atau No. KTP: ", kata, LEBAR_BARIS);

            /* [M8 - Sequential search] */
            for (i = 0; i < d->jumlah_transaksi; i++)
            {
                if (mengandung_kata(d->transaksi[i].nama, kata) ||
                    strcmp(d->transaksi[i].ktp, kata) == 0)
                {
                    if (n == 0)
                    {
                        tampilkan_header_transaksi();
                    }
                    tampilkan_baris_transaksi(d, i);
                    n++;
                }
            }

            if (n == 0)
            {
                printf("Data pembeli tidak ditemukan.\n");
            }
            else
            {
                tampilkan_garis('-', 78);
            }
        }
    }
    while (pilihan != 0);
}

/* [M9 - Array 2D] & [M7 - Rekursi] Statistik penjualan tiket */
void tampilkan_statistik(const Data *d)
{
    int    terjual[JUMLAH_KATEGORI][JUMLAH_HARI];
    double pendapatan_aktif[MAX_TRANSAKSI];
    int    k;
    int    h;
    int    i;
    int    n_aktif = 0;
    int    total_terjual = 0;
    int    kapasitas_total = JUMLAH_KATEGORI * JUMLAH_HARI * TOTAL_KURSI;
    double total_pendapatan;

    for (k = 0; k < JUMLAH_KATEGORI; k++)
    {
        for (h = 0; h < JUMLAH_HARI; h++)
        {
            terjual[k][h]  = hitung_kursi(d, k, h, SEAT_TERJUAL);
            total_terjual += terjual[k][h];
        }
    }

    for (i = 0; i < d->jumlah_transaksi; i++)
    {
        if (d->transaksi[i].status == TRX_AKTIF)
        {
            pendapatan_aktif[n_aktif++] = d->transaksi[i].total;
        }
    }

    /* Menghitung total pendapatan menggunakan fungsi rekursif [M7] */
    total_pendapatan = jumlah_rekursif(pendapatan_aktif, n_aktif);

    printf("\n");
    tampilkan_garis('=', 56);
    printf("\t   STATISTIK PENJUALAN TIKET\n");
    tampilkan_garis('=', 56);
    printf("%-14s %10s %10s %14s\n", "Kategori", "Sabtu", "Minggu", "Total Terjual");
    tampilkan_garis('-', 56);

    for (k = 0; k < JUMLAH_KATEGORI; k++)
    {
        printf("%-14s %10d %10d %14d\n",
               d->kategori[k].nama,
               terjual[k][0],
               terjual[k][1],
               terjual[k][0] + terjual[k][1]);
    }

    tampilkan_garis('-', 56);
    printf("Total Tiket Terjual : %d / %d kursi (%.1f%%)\n",
           total_terjual, kapasitas_total, (double) total_terjual / kapasitas_total * 100.0);
    printf("Transaksi Aktif     : %d transaksi\n", n_aktif);
    printf("TOTAL PENDAPATAN    : Rp %.0f\n", total_pendapatan);
    tampilkan_garis('=', 56);
}