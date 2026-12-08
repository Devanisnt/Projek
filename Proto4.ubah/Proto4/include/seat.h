#ifndef SEAT_H
#define SEAT_H

#include "common.h"

void inisialisasi_data(Data *d);
int  hitung_kursi(const Data *d, int k, int h, int status);
int  cek_kursi_kosong(const Data *d, int k, int h, int nomor);
void ubah_status_kursi(Data *d, int k, int h, int nomor, int status);
void lepas_kursi(Data *d, const Transaksi *t);
void tampilkan_kategori(const Data *d);
void tampilkan_denah(const Data *d, int k, int h);
int  pilih_hari(const char prompt[]);

#endif