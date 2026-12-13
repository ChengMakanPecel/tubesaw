#include "registrasi.h"

int main() {
    ListMhs LM;
    ListMK LK;
    ListRelasi LR;

    createListMhs(LM);
    createListMK(LK);
    createListRelasi(LR);

    infotypeMhs m1, m2, m3;
    m1.nim = "108092500007"; m1.nama = "Ananda Cheng Hoo"; m1.jurusan = "Teknologi Informasi"; m1.semester = 3;
    m2.nim = "103092400047"; m2.nama = "Revo Ardyhansa"; m2.jurusan = "Teknologi Informasi"; m2.semester = 5;
    m3.nim = "108092500022"; m3.nama = "Ahmad Alzeki"; m3.jurusan = "Teknologi Informasi"; m3.semester = 1;

    insertLastMhs(LM, alokasiMhs(m1));
    insertLastMhs(LM, alokasiMhs(m2));
    insertLastMhs(LM, alokasiMhs(m3));

    infotypeMK k1, k2, k3, k4, k5, k6;
    k1.nama = "Kalkulus"; k1.sks = 3; k1.tingkat = 1;
    k2.nama = "Alpro"; k2.sks = 4; k2.tingkat = 1;
    k3.nama = "Bahasa Inggris"; k3.sks = 2; k3.tingkat = 1;
    k4.nama = "Struktur Data"; k4.sks = 4; k4.tingkat = 2;
    k5.nama = "Pemrograman Web"; k5.sks = 3; k5.tingkat = 3;
    k6.nama = "Kecerdasan Buatan"; k6.sks = 3; k6.tingkat = 4;

    insertFirstMK(LK, alokasiMK(k1));
    insertFirstMK(LK, alokasiMK(k2));
    insertFirstMK(LK, alokasiMK(k3));
    insertFirstMK(LK, alokasiMK(k4));
    insertFirstMK(LK, alokasiMK(k5));
    insertFirstMK(LK, alokasiMK(k6));

    int menu;
    do {
        cout << "\n=== DATA REGISTRASI MAHASISWA ===" << endl;
        cout << "1. Tambah Mahasiswa" << endl;
        cout << "2. Tambah Mata Kuliah" << endl;
        cout << "3. Registrasi Matkul (Relasi)" << endl;
        cout << "4. Hapus Mata Kuliah" << endl;
        cout << "5. Hapus Mahasiswa" << endl;
        cout << "6. Tampilkan Semua Data" << endl;
        cout << "7. Tampilkan Mahasiswa dari Matkul Tertentu" << endl;
        cout << "8. Tampilkan Matkul dari Mahasiswa Tertentu" << endl;
        cout << "9. Tampilkan Matkul Peminat Terbanyak & Tersedikit" << endl;
        cout << "10. Tampilkan Semua Mata Kuliah" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu : ";
        cin >> menu;
        cin.ignore();

        switch (menu) {
            case 1: {
                infotypeMhs dataMhs;
                cout << "NIM      : "; getline(cin, dataMhs.nim);
                cout << "Nama     : "; getline(cin, dataMhs.nama);
                cout << "Jurusan  : "; getline(cin, dataMhs.jurusan);
                cout << "Semester : "; cin >> dataMhs.semester;
                cin.ignore();

                if (dataMhs.semester < 1) {
                    cout << "Semester tidak valid!" << endl;
                } else {
                    insertLastMhs(LM, alokasiMhs(dataMhs));
                    cout << "Mahasiswa berhasil ditambahkan." << endl;
                }
                break;
            }
            case 2: {
                infotypeMK dataMK;
                cout << "Nama MK     : "; getline(cin, dataMK.nama);
                cout << "SKS         : "; cin >> dataMK.sks;
                cout << "Tingkat(1-4): "; cin >> dataMK.tingkat;
                cin.ignore();

                if (dataMK.tingkat < 1 || dataMK.tingkat > 4) {
                    cout << "Tingkat harus antara 1 sampai 4!" << endl;
                } else {
                    insertFirstMK(LK, alokasiMK(dataMK));
                    cout << "Mata kuliah berhasil ditambahkan." << endl;
                }
                break;
            }
            case 3: {
                string nim, namaMK;
                cout << "NIM Mahasiswa : "; getline(cin, nim);
                cout << "Nama Matkul   : "; getline(cin, namaMK);
                hubungkanMhsMK(LM, LK, LR, nim, namaMK);
                break;
            }
            case 4: {
                string namaMK;
                cout << "Nama Matkul yang dihapus : "; getline(cin, namaMK);
                hapusMK(LK, LR, namaMK);
                break;
            }
            case 5: {
                string nim;
                cout << "NIM Mahasiswa yang dihapus : "; getline(cin, nim);
                hapusMhs(LM, LR, nim);
                break;
            }
            case 6: {
                tampilSemua(LM, LR);
                break;
            }
            case 7: {
                string namaMK;
                cout << "Masukkan Nama Matkul : "; getline(cin, namaMK);
                tampilMhsDariMK(LK, LR, namaMK);
                break;
            }
            case 8: {
                string nim;
                cout << "Masukkan NIM Mahasiswa : "; getline(cin, nim);
                tampilMKDariMhs(LM, LR, nim);
                break;
            }
            case 9: {
                tampilPeminatTerbanyakTersedikit(LK, LR);
                break;
            }
            case 10: {
                tampilSemuaMK(LK);
                break;
            }
            case 0: {
                cout << "Program selesai." << endl;
                break;
            }
            default: {
                cout << "Menu tidak tersedia." << endl;
                break;
            }
        }
    } while (menu != 0);

    return 0;
}
