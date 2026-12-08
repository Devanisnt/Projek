#ifndef LAPORAN_H
#define LAPORAN_H

#include "common.h"

/* [M7 - Rekursi] */
double jumlah_rekursif(const double data[], int n);

/* [M14 - Insertion Sort] */
void urutkan_indeks(const Data *d, int idx[], int n, int kriteria);

/* Fitur laporan, pencarian, & statistik */
void menu_riwayat_user(const Data *d);
void menu_pembeli(const Data *d);
void tampilkan_statistik(const Data *d);

#endif