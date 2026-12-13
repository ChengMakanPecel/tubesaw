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

adrMK alokasiMK(infotypeMK data) {
    adrMK P = new elmMK;
    P->info = data;
    P->next = NULL;
    return P;
}

adrRelasi alokasiRelasi(adrMhs m, adrMK k) {
    adrRelasi P = new elmRelasi;
    P->mhs = m;
    P->mk = k;
    P->next = NULL;
    return P;
}

void insertLastMhs(ListMhs &LM, adrMhs P) {
    if (LM.first == NULL) {
        LM.first = P;
        LM.last = P;
    } else {
        P->prev = LM.last;
        LM.last->next = P;
        LM.last = P;
    }
}

void insertFirstMK(ListMK &LK, adrMK P) {
    if (LK.first == NULL) {
        LK.first = P;
    } else {
        P->next = LK.first;
        LK.first = P;
    }
}

void insertAfterRelasi(ListRelasi &LR, adrRelasi Prec, adrRelasi P) {
    if (LR.first == NULL) {
        LR.first = P;
    } else if (Prec != NULL) {
        P->next = Prec->next;
        Prec->next = P;
    }
}

adrMhs cariMhs(ListMhs LM, string nim) {
    adrMhs bantu = LM.first;
    while (bantu != NULL) {
        if (bantu->info.nim == nim) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return NULL;
}

adrMK cariMK(ListMK LK, string namaMK) {
    adrMK bantu = LK.first;
    while (bantu != NULL) {
        if (bantu->info.nama == namaMK) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return NULL;
}

adrRelasi cariRelasi(ListRelasi LR, string nim, string namaMK) {
    adrRelasi bantu = LR.first;
    while (bantu != NULL) {
        if (bantu->mhs->info.nim == nim && bantu->mk->info.nama == namaMK) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return NULL;
}

int hitungSKS(ListRelasi LR, string nim) {
    int jumlah = 0;
    adrRelasi bantu = LR.first;
    while (bantu != NULL) {
        if (bantu->mhs->info.nim == nim) {
            jumlah = jumlah + bantu->mk->info.sks;
        }
        bantu = bantu->next;
    }
    return jumlah;
}

int cekTingkatWajib(int semester) {
    int tingkat = (semester + 1) / 2;
    if (tingkat > 4) {
        tingkat = 4;
    }
    return tingkat;
}

void hubungkanMhsMK(ListMhs LM, ListMK LK, ListRelasi &LR, string nim, string namaMK) {
    adrMhs m = cariMhs(LM, nim);
    adrMK k = cariMK(LK, namaMK);

    if (m == NULL || k == NULL) {
        cout << "NIM atau nama matkul tidak ditemukan!" << endl;
        return;
    }

    if (cariRelasi(LR, nim, namaMK) != NULL) {
        cout << "Mahasiswa sudah mengambil matkul tersebut!" << endl;
        return;
    }

    if (k->info.tingkat < 1 || k->info.tingkat > 4) {
        cout << "Tingkat matkul tidak valid (harus 1-4)!" << endl;
        return;
    }

    int tingkatWajib = cekTingkatWajib(m->info.semester);
    if (k->info.tingkat != tingkatWajib) {
        cout << "Gagal! Semester " << m->info.semester
             << " hanya boleh ambil matkul tingkat " << tingkatWajib << endl;
        return;
    }

    int sksLama = hitungSKS(LR, nim);
    if (sksLama + k->info.sks > 24) {
        cout << "Gagal! Total SKS melebihi 24 (SKS sekarang: " << sksLama << ")" << endl;
        return;
    }

    adrRelasi R = alokasiRelasi(m, k);
    if (LR.first == NULL) {
        insertAfterRelasi(LR, NULL, R);
    } else {
        insertAfterRelasi(LR, LR.first, R);
    }
    cout << "Berhasil registrasi matkul " << k->info.nama << " untuk " << m->info.nama << endl;
}

void hapusNodeRelasi(ListRelasi &LR, adrRelasi P) {
    if (LR.first == NULL || P == NULL) {
        return;
    }

    if (LR.first == P) {
        LR.first = P->next;
    } else {
        adrRelasi prec = LR.first;
        while (prec != NULL && prec->next != P) {
            prec = prec->next;
        }
        if (prec != NULL) {
            prec->next = P->next;
        }
    }
    delete P;
}

void hapusMhs(ListMhs &LM, ListRelasi &LR, string nim) {
    adrMhs target = cariMhs(LM, nim);
    if (target == NULL) {
        cout << "Data mahasiswa tidak ditemukan!" << endl;
        return;
    }

    adrRelasi bantu = LR.first;
    while (bantu != NULL) {
        adrRelasi simpanNext = bantu->next;
        if (bantu->mhs == target) {
            hapusNodeRelasi(LR, bantu);
        }
        bantu = simpanNext;
    }

    if (target == LM.first && target == LM.last) {
        LM.first = NULL;
        LM.last = NULL;
    } else if (target == LM.first) {
        LM.first = target->next;
        LM.first->prev = NULL;
    } else if (target == LM.last) {
        LM.last = target->prev;
        LM.last->next = NULL;
    } else {
        target->prev->next = target->next;
        target->next->prev = target->prev;
    }
    delete target;
    cout << "Data mahasiswa berhasil dihapus." << endl;
}

void hapusMK(ListMK &LK, ListRelasi &LR, string namaMK) {
    adrMK target = cariMK(LK, namaMK);
    if (target == NULL) {
        cout << "Data matkul tidak ditemukan!" << endl;
        return;
    }

    adrRelasi bantu = LR.first;
    while (bantu != NULL) {
        adrRelasi simpanNext = bantu->next;
        if (bantu->mk == target) {
            hapusNodeRelasi(LR, bantu);
        }
        bantu = simpanNext;
    }

    if (target == LK.first) {
        LK.first = target->next;
    } else {
        adrMK prec = LK.first;
        while (prec != NULL && prec->next != target) {
            prec = prec->next;
        }
        if (prec != NULL) {
            prec->next = target->next;
        }
    }
    delete target;
    cout << "Data matkul berhasil dihapus." << endl;
}

void tampilSemua(ListMhs LM, ListRelasi LR) {
    adrMhs m = LM.first;
    if (m == NULL) {
        cout << "Data mahasiswa kosong." << endl;
        return;
    }

    while (m != NULL) {
        cout << "\nNIM     : " << m->info.nim << endl;
        cout << "Nama    : " << m->info.nama << " (Semester " << m->info.semester << ")" << endl;
        cout << "Jurusan : " << m->info.jurusan << endl;
        cout << "Matkul yang diambil:" << endl;

        adrRelasi r = LR.first;
        bool ketemu = false;
        while (r != NULL) {
            if (r->mhs == m) {
                cout << "  - " << r->mk->info.nama
                     << " (" << r->mk->info.sks << " SKS, Tingkat " << r->mk->info.tingkat << ")" << endl;
                ketemu = true;
            }
            r = r->next;
        }
        if (!ketemu) {
            cout << "  - Belum ada matkul yang diambil" << endl;
        }
        cout << "------------------------------------" << endl;
        m = m->next;
    }
}

void tampilSemuaMK(ListMK LK) {
    adrMK k = LK.first;
    if (k == NULL) {
        cout << "Data mata kuliah masih kosong." << endl;
        return;
    }

    cout << "\n=== DAFTAR MATA KULIAH TERSEDIA ===" << endl;
    int nomor = 1;
    while (k != NULL) {
        cout << nomor << ". " << k->info.nama
             << " (" << k->info.sks << " SKS | Tingkat " << k->info.tingkat << ")" << endl;
        nomor++;
        k = k->next;
    }
    cout << "------------------------------------" << endl;
}

void tampilMhsDariMK(ListMK LK, ListRelasi LR, string namaMK) {
    adrMK k = cariMK(LK, namaMK);
    if (k == NULL) {
        cout << "Matkul tidak ditemukan!" << endl;
        return;
    }

    cout << "\nDaftar mahasiswa yang mengambil " << k->info.nama << ":" << endl;
    adrRelasi r = LR.first;
    bool ketemu = false;
    while (r != NULL) {
        if (r->mk == k) {
            cout << "- " << r->mhs->info.nim << " | " << r->mhs->info.nama << endl;
            ketemu = true;
        }
        r = r->next;
    }
    if (!ketemu) {
        cout << "- Belum ada mahasiswa yang mengambil" << endl;
    }
}

void tampilMKDariMhs(ListMhs LM, ListRelasi LR, string nim) {
    adrMhs m = cariMhs(LM, nim);
    if (m == NULL) {
        cout << "Mahasiswa tidak ditemukan!" << endl;
        return;
    }

    cout << "\nDaftar matkul yang diambil " << m->info.nama << ":" << endl;
    adrRelasi r = LR.first;
    bool ketemu = false;
    while (r != NULL) {
        if (r->mhs == m) {
            cout << "- " << r->mk->info.nama
                 << " (" << r->mk->info.sks << " SKS, Tingkat " << r->mk->info.tingkat << ")" << endl;
            ketemu = true;
        }
        r = r->next;
    }
    if (!ketemu) {
        cout << "- Belum ada matkul yang diambil" << endl;
    }
}

void tampilPeminatTerbanyakTersedikit(ListMK LK, ListRelasi LR) {
    if (LK.first == NULL) {
        cout << "Data matkul masih kosong." << endl;
        return;
    }

    adrMK k = LK.first;
    adrMK mkTerbanyak = k;
    adrMK mkTersedikit = k;

    int jmlAwal = 0;
    adrRelasi r = LR.first;
    while (r != NULL) {
        if (r->mk == k) {
            jmlAwal++;
        }
        r = r->next;
    }

    int maxPeminat = jmlAwal;
    int minPeminat = jmlAwal;

    k = k->next;
    while (k != NULL) {
        int hitung = 0;
        r = LR.first;
        while (r != NULL) {
            if (r->mk == k) {
                hitung++;
            }
            r = r->next;
        }

        if (hitung > maxPeminat) {
            maxPeminat = hitung;
            mkTerbanyak = k;
        }
        if (hitung < minPeminat) {
            minPeminat = hitung;
            mkTersedikit = k;
        }
        k = k->next;
    }

    cout << "\nMatkul peminat terbanyak  : " << mkTerbanyak->info.nama << " (" << maxPeminat << " orang)" << endl;
    cout << "Matkul peminat tersedikit : " << mkTersedikit->info.nama << " (" << minPeminat << " orang)" << endl;
}
