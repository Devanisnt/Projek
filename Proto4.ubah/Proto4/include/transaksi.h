#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "common.h"

/* Validasi data diri */
void baca_ktp(const char prompt[], char ktp[]);
void baca_hp(const char prompt[], char hp[]);
int  baca_data_diri(Transaksi *t);

/* Perhitungan biaya */
double hitung_subtotal(double harga, int jumlah);
double hitung_diskon(double subtotal, int member);
double hitung_pajak(double dasar_pajak);
double hitung_biaya_admin(int jumlah);

/* Pencarian & tampilan terpisah Struk dan E-Tiket */
int  cari_indeks_kode(const Data *d, int kode);
int  hitung_tiket_ktp(const Data *d, const char ktp[], int hari);
void tampilkan_header_transaksi(void);
void tampilkan_baris_transaksi(const Data *d, int idx);
void cetak_struk(const Data *d, const Transaksi *t, int sudah_bayar);
void cetak_etiket(const Data *d, const Transaksi *t);

/* Menu transaksi */
void tampilkan_info_konser(void);
void proses_pemesanan(Data *d);
void menu_cetak_etiket(const Data *d);
void proses_batal_tiket(Data *d);

#endif