#ifndef LAPORAN_H
#define LAPORAN_H

#include "common.h"

void cariTiket(void);
void urutkanTiket(void);
void laporanPenjualan(void);

/* sorting: bubble untuk total, selection untuk nama dan kode */
void urutTotalDesc(Tiket *a, int n);
void urutNamaAsc(Tiket *a, int n);
void urutKodeAsc(Tiket *a, int n);

/* searching: sequential untuk nama, binary untuk kode (prasyarat: urut kode) */
int cariNamaSequential(const Tiket *a, int n, const char *nama);
int cariKodeBinary(const Tiket *a, int n, const char *kode);

void isiRekap(int rekap[MAX_EVENT][JUMLAH_KATEGORI],
              float omzet[MAX_EVENT][JUMLAH_KATEGORI]);

#endif
