#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "common.h"

/* ===================== DEFINISI KONSTANTA GLOBAL ===================== */

const double TARIF_PAJAK           = 0.10;     /* pajak 10%            */
const double DISKON_MEMBER         = 0.10;     /* diskon member 10%    */
const double BIAYA_ADMIN_PER_TIKET = 5000.0;   /* admin Rp5.000/tiket  */

const char NAMA_KONSER[]   = "NCT DREAM TDS 5 : DREAM AFTER DREAM";
const char LOKASI_KONSER[] = "Jakarta International Stadium (JIS)";
const char JAM_PINTU[]     = "17:00 WIB";
const char JAM_MULAI[]     = "19:00 WIB";

/* [M9 - Array 2D char] */
const char NAMA_HARI[JUMLAH_HARI][16]    = { "Sabtu", "Minggu" };
const char TANGGAL_HARI[JUMLAH_HARI][32] = { "Sabtu, 12 Desember 2026",
                                             "Minggu, 13 Desember 2026" };

const char NAMA_AWAL[JUMLAH_KATEGORI][MAX_NAMA_KATEGORI] = {
    "VIP Pink", "Blue", "Purple", "Yellow", "Green"
};
const double HARGA_AWAL[JUMLAH_KATEGORI] = {
    2500000.0, 1900000.0, 1200000.0, 850000.0, 500000.0
};

/* ===================== UTILITAS INPUT & TEKS ===================== */

/* [M5 - while] Membuang sisa karakter di buffer input */
void bersihkan_buffer(void)
{
    int karakter;
    while ((karakter = getchar()) != '\n' && karakter != EOF)
    {
        /* kosong */
    }
}

/* [M10 - fgets + strcspn] Membaca satu baris teks penuh */
void baca_baris(const char prompt[], char buf[], int ukuran)
{
    size_t pos;

    printf("%s", prompt);
    if (fgets(buf, ukuran, stdin) == NULL)
    {
        buf[0] = '\0';
        return;
    }

    pos = strcspn(buf, "\n");
    if (buf[pos] == '\n')
    {
        buf[pos] = '\0';
    }
    else
    {
        bersihkan_buffer();
    }
}

/* [M5 - do-while validasi] Membaca bilangan bulat pada rentang [min, max] */
int baca_int(const char prompt[], int min, int max)
{
    int nilai = 0;
    int hasil;

    do
    {
        printf("%s", prompt);
        hasil = scanf("%d", &nilai);
        bersihkan_buffer();

        if (hasil != 1 || nilai < min || nilai > max)
        {
            printf("Input tidak valid. Masukkan angka %d-%d.\n", min, max);
        }
    }
    while (hasil != 1 || nilai < min || nilai > max);

    return nilai;
}

void baca_teks(const char prompt[], char tujuan[], int maks_panjang)
{
    char buf[LEBAR_BARIS];
    int  panjang;

    do
    {
        baca_baris(prompt, buf, LEBAR_BARIS);
        panjang = (int) strlen(buf);

        if (panjang == 0)
        {
            printf("Tidak boleh kosong.\n");
        }
        else if (panjang > maks_panjang)
        {
            printf("Maksimal %d karakter.\n", maks_panjang);
        }
    }
    while (panjang == 0 || panjang > maks_panjang);

    strcpy(tujuan, buf);
}

/* Membandingkan dua teks tanpa membedakan huruf besar/kecil */
int bandingkan_teks(const char a[], const char b[])
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        int ca = tolower((unsigned char) a[i]);
        int cb = tolower((unsigned char) b[i]);
        if (ca != cb)
        {
            return ca - cb;
        }
        i++;
    }
    return tolower((unsigned char) a[i]) - tolower((unsigned char) b[i]);
}

/* [M6 - Nested loop & M8 - Sequential search] Mencari potongan kata di dalam teks */
int mengandung_kata(const char teks[], const char kata[])
{
    int p_teks = (int) strlen(teks);
    int p_kata = (int) strlen(kata);
    int i;
    int j;
    int cocok;

    if (p_kata == 0)
    {
        return 1;
    }

    for (i = 0; i + p_kata <= p_teks; i++)
    {
        cocok = 1;
        for (j = 0; j < p_kata && cocok; j++)
        {
            if (tolower((unsigned char) teks[i + j]) != tolower((unsigned char) kata[j]))
            {
                cocok = 0;
            }
        }
        if (cocok)
        {
            return 1;
        }
    }
    return 0;
}

int hanya_digit(const char s[])
{
    int i;
    if (s[0] == '\0')
    {
        return 0;
    }
    for (i = 0; s[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char) s[i]))
        {
            return 0;
        }
    }
    return 1;
}

void tampilkan_garis(char simbol, int panjang)
{
    int i;
    for (i = 0; i < panjang; i++)
    {
        printf("%c", simbol);
    }
    printf("\n");
}