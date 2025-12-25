#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct elmPelanggan;
struct elmMenu;
struct elmRelasi;

typedef struct elmPelanggan* adrPelanggan;
typedef struct elmMenu* adrMenu;
typedef struct elmRelasi* adrRelasi;

struct pelanggan {
    string namaP;
    int noTelp;
    string alamat;
};

struct menu {
    string ID;
    string namaM;
    int jumlah;
    int harga;
};

typedef pelanggan infotypeP;
typedef menu infotypeM;

struct elmRelasi {
    adrMenu pemesan;
    adrRelasi nextR;
};

struct elmPelanggan {
    infotypeP infoP;
    adrPelanggan nextP;
    adrRelasi pesanan;
};

struct elmMenu {
    infotypeM infoM;
    adrMenu nextM;
    adrMenu prevM;
};

struct listP {
    adrPelanggan firstP;
};

struct listM {
    adrMenu firstM;
    adrMenu lastM;
};

void createListP(listP &LP);
void createListM(listM &LM);
adrPelanggan createElemenPelanggan(infotypeP x);
adrMenu createElemenMenu(infotypeM x);
void insertPelanggan(listP &LP, adrPelanggan p);
void insertMenu(listP &LP, listM &LM, adrMenu m);
void insertRelasi(listP &LP, listM &LM, string namaPelanggan, string namaMenu); // Insert Relasi

void deletePelanggan(listP &LP, listM &LM, string pelanggan, adrPelanggan &p);
void deleteMenu(listP &LP, listM &LM, string menu, adrMenu &m);
void deleteRelasi(listP &LP, listM &LM, string pelanggan, string menu, adrRelasi &r);

adrPelanggan searchPelanggan(listP LP, string pelanggan);
adrMenu searchMenu(listM LM, string menu);
adrRelasi searchRelasi(listP LP, listM LM, string pelanggan, string menu);

void showPelanggan(listP LP);
void showMenu(listM LM);
void showDataPelangganTertentu(listP LP);
void showDataMenuTertentu(listM LM, listP LP);
void showPelangganDariMenuTertentu(listM LM, listP LP);
void showAllPesananPelanggan(listP LP);
void showAllMenuYangSudahDipesan(listM LM, listP LP);

void countJumlahMenuPadaPelanggan(listP LP);
void countJumlahPelangganPadaMenu(listM LM, listP LP);
int countJumlahMenuYangTidakDipesan(listM LM, listP LP);
void countJumlahPelangganYangTidakMemesan(listP LP);
int countJumlahPelangganYangTidakMemesanMenuApapun(listP LP);

void editRelasi(listP &LP, listM &LM, string pelangganLama, string menuLama, string pelangganBaru, string menuBaru);

void clearScreen();
int selamatDatang();
void opsiSelamatDatang(listP &LP, listM &LM);
int penambahanData();
void opsiPenambahanData(listP &LP, listM &LM);
void penambahanDataPelanggan(listP &LP);
void penambahanDataMenu(listM &LM, listP &LP);
int tampilanData();
void opsiTampilanData(listP &LP, listM &LM);
int hitungData();
void opsiHitungData(listP &LP, listM &LM);
int hapusData();
void opsiHapusData(listP &LP, listM &LM);
int editData();
void opsiEditData(listP &LP, listM &LM);

#endif // TUBES_H_INCLUDED
