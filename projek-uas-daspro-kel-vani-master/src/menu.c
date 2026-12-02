#include <stdio.h>
#include "menu.h"
#include "common.h"
#include "event.h"
#include "transaksi.h"
#include "laporan.h"
#include "storage.h"

const char *namaKategori(int kategori) {
    switch (kategori) {
        case 0: return "VIP";
        case 1: return "Reguler";
        case 2: return "Ekonomi";
        default: return "-";
    }
}

void bersihkanBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* buang sisa baris */
    }
}

void tampilkanMenu(void) {
    puts("=== TIKETKONSER ===");
    puts("1. Lihat daftar konser");
    puts("2. Beli tiket");
    puts("3. Lihat semua transaksi");
    puts("4. Cari tiket");
    puts("5. Urutkan transaksi");
    puts("6. Laporan penjualan");
    puts("7. Simpan data");
    puts("8. Muat data");
    puts("0. Keluar");
    printf("Pilihan: ");
}

void jalankanMenu(void) {
    int pilihan;

    do {
        tampilkanMenu();
        if (scanf("%d", &pilihan) != 1) {
            bersihkanBuffer();
            puts("Input harus angka.");
            continue;
        }
        switch (pilihan) {
            case 1:
                tampilkanDaftarEvent();
                break;
            case 2:
                beliTiket();
                break;
            case 3:
                tampilkanSemuaTiket();
                break;
            case 4:
                cariTiket();
                break;
            case 5:
                urutkanTiket();
                break;
            case 6:
                laporanPenjualan();
                break;
            case 7:
                puts(simpanEvent() && simpanTiket() ? "Data tersimpan." : "Gagal menyimpan data.");
                break;
            case 8:
                puts(muatEvent() && muatTiket() ? "Data dimuat." : "Gagal memuat data.");
                break;
            case 0:
                puts("Keluar dari program.");
                break;
            default:
                puts("Pilihan tidak tersedia.");
                break;
        }
    } while (pilihan != 0);
}
