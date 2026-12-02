#ifndef EVENT_H
#define EVENT_H

void inisialisasiEvent(void);
void tampilkanDaftarEvent(void);
int  cariEvent(const char *id);
int  stokTersisa(int indexEvent, int kategori);
void tampilkanKategori(int indexEvent);

#endif
