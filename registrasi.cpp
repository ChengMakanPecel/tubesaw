#include "registrasi.h"

void createListMhs(ListMhs &LM) {
    LM.first = NULL;
    LM.last = NULL;
}

void createListMK(ListMK &LK) {
    LK.first = NULL;
}

void createListRelasi(ListRelasi &LR) {
    LR.first = NULL;
}

adrMhs alokasiMhs(infotypeMhs data) {
    adrMhs P = new elmMhs;
    P->info = data;
    P->next = NULL;
    P->prev = NULL;
    return P;
}
