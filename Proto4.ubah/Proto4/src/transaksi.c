#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "common.h"
#include "seat.h"
#include "transaksi.h"

/* ===================== VALIDASI DATA DIRI ===================== */

void baca_ktp(const char prompt[], char ktp[])
{
    char buf[20];
    int  valid;

    do
    {
        baca_teks(prompt, buf, 16);
        valid = (strlen(buf) == 16) && hanya_digit(buf);
        if (!valid)
        {
            printf("No. KTP harus tepat 16 digit angka.\n");
        }
    }
    while (!valid);

    strcpy(ktp, buf);
}

void baca_hp(const char prompt[], char hp[])
{
    char buf[MAX_HP];
    int  panjang;
    int  valid;

    do
    {
        baca_teks(prompt, buf, MAX_HP - 1);
        panjang = (int) strlen(buf);
        valid   = hanya_digit(buf) && (panjang >= 10) && (panjang <= 13);
        if (!valid)
        {
            printf("No. HP harus berupa 10-13 digit angka.\n");
        }
    }
    while (!valid);

    strcpy(hp, buf);
}

/* [M11 - Pointer] Mengisi struct Transaksi melalui parameter pointer */
int baca_data_diri(Transaksi *t)
{
    printf("\n--- DATA DIRI PEMBELI ---\n");
    baca_teks("Nama lengkap (sesuai KTP) : ", t->nama, MAX_NAMA - 1);
    baca_ktp("No. KTP (16 digit)        : ", t->ktp);
    baca_hp("No. HP (10-13 digit)      : ", t->hp);
    t->umur = baca_int("Umur saat ini (tahun)     : ", 1, 120);

    /* [M4 - Seleksi if] Validasi usia minimal 17 tahun */
    if (t->umur < USIA_MINIMAL)
    {
        printf("\nMaaf, usia Anda %d tahun. Pembeli minimal berusia %d tahun.\n",
               t->umur, USIA_MINIMAL);
        return 0;
    }

    printf("Verifikasi usia berhasil (%d tahun).\n", t->umur);
    return 1;
}

/* ===================== PERHITUNGAN BIAYA ===================== */

double hitung_subtotal(double harga, int jumlah)
{
    return harga * jumlah;   /* [M3 - konversi implisit int -> double] */
}

/* [M4 - Ternary operator] Diskon 10% khusus anggota fan club */
double hitung_diskon(double subtotal, int member)
{
    return (member == 1) ? (subtotal * DISKON_MEMBER) : 0.0;
}

double hitung_pajak(double dasar_pajak)
{
    return dasar_pajak * TARIF_PAJAK;
}

double hitung_biaya_admin(int jumlah)
{
    return BIAYA_ADMIN_PER_TIKET * jumlah;
}

/* ===================== PENCARIAN & TAMPILAN TRANSAKSI ===================== */

/* [M8 - Sequential search] Mencari transaksi berdasarkan kode booking */
int cari_indeks_kode(const Data *d, int kode)
{
    int i;
    for (i = 0; i < d->jumlah_transaksi; i++)
    {
        if (d->transaksi[i].kode == kode)
        {
            return i;
        }
    }
    return -1;
}

int hitung_tiket_ktp(const Data *d, const char ktp[], int hari)
{
    int i;
    int total = 0;

    for (i = 0; i < d->jumlah_transaksi; i++)
    {
        if (strcmp(d->transaksi[i].ktp, ktp) == 0 &&
            d->transaksi[i].hari == hari &&
            d->transaksi[i].status == TRX_AKTIF)
        {
            total += d->transaksi[i].jumlah;
        }
    }
    return total;
}

void tampilkan_header_transaksi(void)
{
    tampilkan_garis('-', 78);
    printf("%-6s %-18s %-11s %-8s %-14s %-10s\n",
           "Kode", "Nama", "Kategori", "Hari", "Total", "Status");
    tampilkan_garis('-', 78);
}

void tampilkan_baris_transaksi(const Data *d, int idx)
{
    const Transaksi *t = &d->transaksi[idx];
    printf("%-6d %-18.18s %-11.11s %-8s Rp %-11.0f %-10s\n",
           t->kode,
           t->nama,
           d->kategori[t->kategori].nama,
           NAMA_HARI[t->hari],
           t->total,
           (t->status == TRX_AKTIF) ? "AKTIF" : "BATAL");
}

/* OUTPUT 1: STRUK PEMBAYARAN (Khusus rincian transaksi & biaya) */
void cetak_struk(const Data *d, const Transaksi *t, int sudah_bayar)
{
    int i;

    printf("\n");
    tampilkan_garis('=', 50);
    if (sudah_bayar)
    {
        printf("          STRUK PEMBAYARAN TIKET - LUNAS\n");
    }
    else
    {
        printf("          RINCIAN PESANAN (BELUM DIBAYAR)\n");
    }
    tampilkan_garis('=', 50);
    printf("Kode Booking    : %d\n", t->kode);
    printf("Nama Pemesan    : %s\n", t->nama);
    printf("Kategori Tiket  : %s\n", d->kategori[t->kategori].nama);
    printf("Hari Konser     : %s\n", TANGGAL_HARI[t->hari]);
    printf("Nomor Kursi     : ");
    for (i = 0; i < t->jumlah; i++)
    {
        printf("#%02d%s", t->nomor_kursi[i], (i < t->jumlah - 1) ? ", " : "");
    }
    printf("\n");
    tampilkan_garis('-', 50);
    printf("Harga Satuan    : Rp %.0f\n", t->harga_satuan);
    printf("Jumlah Tiket    : %d tiket\n", t->jumlah);
    printf("Subtotal        : Rp %.0f\n", t->subtotal);
    printf("Diskon Member   : -Rp %.0f\n", t->diskon);
    printf("Pajak (10%%)     : Rp %.0f\n", t->pajak);
    printf("Biaya Layanan   : Rp %.0f\n", t->biaya_admin);
    tampilkan_garis('-', 50);
    printf("TOTAL BAYAR     : Rp %.0f\n", t->total);
    printf("Status Bayar    : %s\n", sudah_bayar ? "LUNAS" : "MENUNGGU KONFIRMASI");
    tampilkan_garis('=', 50);
}

/* OUTPUT 2: E-TIKET RESMI (Khusus akses masuk venue konser) */
void cetak_etiket(const Data *d, const Transaksi *t)
{
    int i;

    printf("\n");
    tampilkan_garis('=', 54);
    printf("               E-TIKET RESMI KONSER\n");
    printf("        %s\n", NAMA_KONSER);
    tampilkan_garis('=', 54);
    printf("Kode Booking   : %d\n", t->kode);
    printf("Status Tiket   : %s\n", (t->status == TRX_AKTIF) ? "AKTIF / VALID" : "DIBATALKAN");
    tampilkan_garis('-', 54);
    printf("DATA PEMEGANG TIKET\n");
    printf("Nama Lengkap   : %s\n", t->nama);
    printf("No. KTP        : %s\n", t->ktp);
    printf("Usia / No. HP  : %d tahun / %s\n", t->umur, t->hp);
    tampilkan_garis('-', 54);
    printf("DETAIL ACARA & AKSES KURSI\n");
    printf("Lokasi Venue   : %s\n", LOKASI_KONSER);
    printf("Tanggal Konser : %s\n", TANGGAL_HARI[t->hari]);
    printf("Open Gate      : %s   |   Showtime : %s\n", JAM_PINTU, JAM_MULAI);
    printf("Kategori       : %s (%d tiket)\n", d->kategori[t->kategori].nama, t->jumlah);
    printf("Nomor Kursi    : ");
    for (i = 0; i < t->jumlah; i++)
    {
        printf("[ %02d ] ", t->nomor_kursi[i]);
    }
    printf("\n");
    tampilkan_garis('-', 54);
    printf("PENTING: Tunjukkan E-Tiket ini beserta KTP asli yang\n");
    printf("sesuai saat penukaran wristband di pintu masuk.\n");
    tampilkan_garis('=', 54);
}

/* ===================== FITUR TRANSAKSI USER ===================== */

void tampilkan_info_konser(void)
{
    int i;

    printf("\n");
    tampilkan_garis('=', 62);
    printf("\t\t      INFORMASI KONSER\n");
    tampilkan_garis('=', 62);
    printf("Konser   : %s\n", NAMA_KONSER);
    printf("Lokasi   : %s\n", LOKASI_KONSER);
    for (i = 0; i < JUMLAH_HARI; i++)
    {
        printf("Hari %d   : %s\n", i + 1, TANGGAL_HARI[i]);
    }
    printf("Waktu    : Pintu dibuka %s | Konser mulai %s\n", JAM_PINTU, JAM_MULAI);
    printf("Syarat   : Minimal usia %d tahun & membawa KTP asli.\n", USIA_MINIMAL);
    tampilkan_garis('=', 62);
}

void proses_pemesanan(Data *d)
{
    Transaksi t = {0};
    char      prompt[48];
    int       k;
    int       h;
    int       sisa;
    int       batas;
    int       i;
    int       nomor;
    int       valid;
    int       member;
    int       konfirmasi;
    double    dasar;

    if (d->jumlah_transaksi >= MAX_TRANSAKSI)
    {
        printf("Kapasitas transaksi penuh.\n");
        return;
    }

    if (!baca_data_diri(&t))
    {
        return;
    }

    tampilkan_kategori(d);
    k = baca_int("\nPilih kategori (0 = batal): ", 0, JUMLAH_KATEGORI) - 1;
    if (k < 0)
    {
        printf("Pemesanan dibatalkan.\n");
        return;
    }

    printf("\n");
    h = pilih_hari("Pilih hari konser (1-2): ");

    sisa = hitung_kursi(d, k, h, SEAT_KOSONG);
    if (sisa <= 0)
    {
        printf("Maaf, tiket %s hari %s sudah HABIS.\n", d->kategori[k].nama, NAMA_HARI[h]);
        return;
    }

    batas = MAKS_TIKET - hitung_tiket_ktp(d, t.ktp, h);
    if (batas <= 0)
    {
        printf("KTP ini sudah mencapai batas %d tiket untuk hari %s.\n", MAKS_TIKET, NAMA_HARI[h]);
        return;
    }
    batas = (sisa < batas) ? sisa : batas;

    tampilkan_denah(d, k, h);
    printf("Maksimal tiket yang dapat dibeli: %d\n", batas);
    t.jumlah   = baca_int("Jumlah tiket                    : ", 1, batas);
    t.kategori = k;
    t.hari     = h;

    for (i = 0; i < t.jumlah; i++)
    {
        snprintf(prompt, sizeof(prompt), "Nomor kursi ke-%d (1-%d)         : ", i + 1, TOTAL_KURSI);
        do
        {
            nomor = baca_int(prompt, 1, TOTAL_KURSI);
            valid = cek_kursi_kosong(d, k, h, nomor);
            if (!valid)
            {
                printf("Kursi #%02d sudah terisi. Pilih nomor lain.\n", nomor);
            }
        }
        while (!valid);

        ubah_status_kursi(d, k, h, nomor, SEAT_TERJUAL);
        t.nomor_kursi[i] = nomor;
    }

    member = baca_int("Dreamies Member? (1=Ya, 0=Tidak): ", 0, 1);

    t.harga_satuan = d->kategori[k].harga;
    t.subtotal     = hitung_subtotal(t.harga_satuan, t.jumlah);
    t.diskon       = hitung_diskon(t.subtotal, member);
    dasar          = t.subtotal - t.diskon;
    t.pajak        = hitung_pajak(dasar);
    t.biaya_admin  = hitung_biaya_admin(t.jumlah);
    t.total        = dasar + t.pajak + t.biaya_admin;
    t.kode         = d->kode_berikutnya;
    t.status       = TRX_AKTIF;

    /* Tampilkan Struk sebelum bayar */
    cetak_struk(d, &t, 0);
    konfirmasi = baca_int("Konfirmasi & bayar? (1=Ya, 0=Batal): ", 0, 1);

    if (konfirmasi == 0)
    {
        lepas_kursi(d, &t);
        printf("Pemesanan dibatalkan. Kursi dikembalikan.\n");
        return;
    }

    d->transaksi[d->jumlah_transaksi] = t;
    d->jumlah_transaksi++;
    d->kode_berikutnya++;

    /* Tampilkan Struk Lunas terlebih dahulu */
    cetak_struk(d, &t, 1);
    printf("Booking berhasil! Simpan kode booking %d Anda.\n", t.kode);

    /* Tampilkan E-Tiket secara terpisah jika diminta */
    if (baca_int("Tampilkan E-Tiket sekarang? (1=Ya, 0=Nanti): ", 0, 1) == 1)
    {
        cetak_etiket(d, &t);
    }
}

void menu_cetak_etiket(const Data *d)
{
    char ktp[17];
    int  kode;
    int  idx;

    if (d->jumlah_transaksi == 0)
    {
        printf("\nBelum ada transaksi.\n");
        return;
    }

    kode = baca_int("\nMasukkan kode booking (0 = kembali): ", 0, 999999);
    if (kode == 0)
    {
        return;
    }

    baca_ktp("Verifikasi No. KTP pembeli         : ", ktp);
    idx = cari_indeks_kode(d, kode);

    if (idx == -1 || strcmp(d->transaksi[idx].ktp, ktp) != 0)
    {
        printf("Kode booking atau No. KTP tidak cocok.\n");
        return;
    }

    if (d->transaksi[idx].status == TRX_BATAL)
    {
        printf("Tiket ini sudah dibatalkan, E-Tiket tidak berlaku.\n");
        return;
    }

    cetak_etiket(d, &d->transaksi[idx]);
}

void proses_batal_tiket(Data *d)
{
    char ktp[17];
    int  kode;
    int  idx;

    if (d->jumlah_transaksi == 0)
    {
        printf("\nBelum ada transaksi.\n");
        return;
    }

    kode = baca_int("\nMasukkan kode booking yang dibatalkan (0 = kembali): ", 0, 999999);
    if (kode == 0)
    {
        return;
    }

    baca_ktp("Verifikasi No. KTP pembeli                         : ", ktp);
    idx = cari_indeks_kode(d, kode);

    if (idx == -1 || strcmp(d->transaksi[idx].ktp, ktp) != 0)
    {
        printf("Kode booking atau No. KTP tidak cocok.\n");
        return;
    }

    if (d->transaksi[idx].status == TRX_BATAL)
    {
        printf("Tiket ini sudah berstatus BATAL.\n");
        return;
    }

    tampilkan_header_transaksi();
    tampilkan_baris_transaksi(d, idx);

    if (baca_int("Yakin batalkan tiket ini? (1=Ya, 0=Tidak): ", 0, 1) == 1)
    {
        lepas_kursi(d, &d->transaksi[idx]);
        d->transaksi[idx].status = TRX_BATAL;
        printf("Tiket berhasil dibatalkan. Kursi telah dibuka kembali.\n");
    }
}