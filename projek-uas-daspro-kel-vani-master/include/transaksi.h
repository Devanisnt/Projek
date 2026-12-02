#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "common.h"

void  beliTiket(void);
void  tampilkanSemuaTiket(void);
void  hitungTotal(Tiket *t);
int   validasiJumlah(int jumlah);
float diskonPersen(int jumlah);

#endif
