#include <stdio.h>
#include "common.h"
#include "menu.h"
#include "storage.h"

Event daftarEvent[MAX_EVENT];
int jumlahEvent = 0;
Tiket daftarTiket[MAX_TIKET];
int jumlahTiket = 0;

int main(void) {
    if (!muatEvent()) {
        puts("Data event tidak ditemukan, memakai data bawaan.");
    }
    if (!muatTiket()) {
        puts("Belum ada transaksi tersimpan.");
    }
    jalankanMenu();
    if (simpanEvent() && simpanTiket()) {
        puts("Data tersimpan. Terima kasih.");
    } else {
        puts("Gagal menyimpan sebagian data. Terima kasih.");
    }
    return 0;
}
