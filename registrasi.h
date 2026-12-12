#ifndef REGISTRASI_H_INCLUDED
#define REGISTRASI_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

struct infotypeMhs {
    string nim;
    string nama;
    string jurusan;
    int semester;
};

struct infotypeMK {
    string nama;
    int sks;
    int tingkat;
};

typedef struct elmMhs *adrMhs;
typedef struct elmMK *adrMK;
typedef struct elmRelasi *adrRelasi;

struct elmMhs {
    infotypeMhs info;
    adrMhs next;
    adrMhs prev;
};

struct elmMK {
    infotypeMK info;
    adrMK next;
};

struct elmRelasi {
    adrMhs mhs;
    adrMK mk;
    adrRelasi next;
};

struct ListMhs {
    adrMhs first;
    adrMhs last;
};

struct ListMK {
    adrMK first;
};

struct ListRelasi {
    adrRelasi first;
};

void createListMhs(ListMhs &LM);
void createListMK(ListMK &LK);
void createListRelasi(ListRelasi &LR);

adrMhs alokasiMhs(infotypeMhs data);
adrMK alokasiMK(infotypeMK data);
adrRelasi alokasiRelasi(adrMhs m, adrMK k);

void insertLastMhs(ListMhs &LM, adrMhs P);
void insertFirstMK(ListMK &LK, adrMK P);
void insertAfterRelasi(ListRelasi &LR, adrRelasi Prec, adrRelasi P);

adrMhs cariMhs(ListMhs LM, string nim);
adrMK cariMK(ListMK LK, string namaMK);
adrRelasi cariRelasi(ListRelasi LR, string nim, string namaMK);

int hitungSKS(ListRelasi LR, string nim);
int cekTingkatWajib(int semester);
void hubungkanMhsMK(ListMhs LM, ListMK LK, ListRelasi &LR, string nim, string namaMK);

void hapusNodeRelasi(ListRelasi &LR, adrRelasi P);
void hapusMhs(ListMhs &LM, ListRelasi &LR, string nim);
void hapusMK(ListMK &LK, ListRelasi &LR, string namaMK);

void tampilSemua(ListMhs LM, ListRelasi LR);
void tampilSemuaMK(ListMK LK);
void tampilMhsDariMK(ListMK LK, ListRelasi LR, string namaMK);
void tampilMKDariMhs(ListMhs LM, ListRelasi LR, string nim);
void tampilPeminatTerbanyakTersedikit(ListMK LK, ListRelasi LR);

#endif
