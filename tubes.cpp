#include "tubes.h"
#include <iostream>
#include <string>
using namespace std;

void createListP(listP &LP) {
    LP.firstP = nullptr;
}

void createListM(listM &LM) {
    LM.firstM = nullptr;
    LM.lastM = nullptr;
}

adrPelanggan createElemenPelanggan(infotypeP x) {
    adrPelanggan p = new elmPelanggan;
    p->infoP = x;
    p->nextP = nullptr;
    p->pesanan = nullptr;
    return p;
}

adrMenu createElemenMenu(infotypeM x) {
    adrMenu m = new elmMenu;
    m->infoM = x;
    m->nextM = nullptr;
    m->prevM = nullptr;
    return m;
}

void insertPelanggan(listP &LP, adrPelanggan p) {
    if (LP.firstP == nullptr) {
        LP.firstP = p;
    } else {
        adrPelanggan q = LP.firstP;
        while (q->nextP != nullptr) {
            q = q->nextP;
        }
        q->nextP = p;
    }
}

void insertMenu(listP &LP, listM &LM, adrMenu m) {
    if (LM.firstM == nullptr && LM.lastM == nullptr) {
        LM.firstM = m;
        LM.lastM = m;
    } else {
        m->prevM = LM.lastM;
        LM.lastM->nextM = m;
        LM.lastM = m;
    }
}

void insertRelasi(listP &LP, listM &LM, string namaPelanggan, string namaMenu) {
    adrPelanggan p = searchPelanggan(LP, namaPelanggan);
    adrMenu m = searchMenu(LM, namaMenu);
    if (!p) { cout << "Pelanggan tidak ditemukan!" << endl; return; }
    if (!m) { cout << "Menu tidak ditemukan!" << endl; return; }

    // Cek duplikat
    adrRelasi r = p->pesanan;
    while (r) {
        if (r->pemesan == m) {
            cout << "Pelanggan sudah memesan menu ini!" << endl;
            return;
        }
        r = r->nextR;
    }

    r = new elmRelasi;
    r->pemesan = m;
    r->nextR = p->pesanan;
    p->pesanan = r;
    cout << "Relasi berhasil ditambahkan!" << endl;
}

void deletePelanggan(listP &LP, listM &LM, string pelanggan, adrPelanggan &p) {
    adrPelanggan cari = searchPelanggan(LP, pelanggan);
    if (cari == nullptr) {
        cout << "Pelanggan tidak ditemukan!" << endl;
        return;
    }

    while (cari->pesanan != nullptr) {
        adrRelasi r = cari->pesanan;
        cari->pesanan = r->nextR;
        delete r;
    }

    if (cari == LP.firstP) {
        LP.firstP = cari->nextP;
        p = cari;
    } else {
        adrPelanggan prev = LP.firstP;
        while (prev->nextP != cari) {
            prev = prev->nextP;
        }
        prev->nextP = cari->nextP;
        p = cari;
    }
    p->nextP = nullptr;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "   Pelanggan " << pelanggan << " Berhasil Dihapus" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
}

void deleteMenu(listP &LP, listM &LM, string menu, adrMenu &m) {
    adrMenu search = searchMenu(LM, menu);
    if (search == nullptr) {
        cout << "Menu tidak ditemukan." << endl;
        return;
    }

    adrPelanggan p = LP.firstP;
    while (p != nullptr) {
        adrRelasi* prevAddr = &(p->pesanan);
        adrRelasi r = p->pesanan;
        while (r != nullptr) {
            if (r->pemesan == search) {
                *prevAddr = r->nextR;
                delete r;
                r = *prevAddr;
            } else {
                prevAddr = &(r->nextR);
                r = r->nextR;
            }
        }
        p = p->nextP;
    }

    if (search == LM.firstM && search == LM.lastM) {
        m = LM.firstM;
        LM.firstM = LM.lastM = nullptr;
    } else if (search == LM.firstM) {
        m = LM.firstM;
        LM.firstM = m->nextM;
        LM.firstM->prevM = nullptr;
    } else if (search == LM.lastM) {
        m = LM.lastM;
        LM.lastM = m->prevM;
        LM.lastM->nextM = nullptr;
    } else {
        m = search;
        m->prevM->nextM = m->nextM;
        m->nextM->prevM = m->prevM;
    }
    m->nextM = m->prevM = nullptr;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "   Menu " << menu << " Berhasil Dihapus" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;

}

void deleteRelasi(listP &LP, listM &LM, string pelanggan, string menu, adrRelasi &r) {
    adrPelanggan p = searchPelanggan(LP, pelanggan);
    if (!p) { cout << "Pelanggan tidak ditemukan!" << endl; return; }

    adrRelasi rel = p->pesanan;
    adrRelasi prev = nullptr;
    while (rel && rel->pemesan->infoM.namaM != menu) {
        prev = rel;
        rel = rel->nextR;
    }

    if (!rel) { cout << "Relasi tidak ditemukan!" << endl; return; }

    if (!prev) {
        p->pesanan = rel->nextR;
    } else {
        prev->nextR = rel->nextR;
    }
    delete rel;
    cout << "Relasi dihapus!" << endl;
}

adrPelanggan searchPelanggan(listP LP, string pelanggan) {
    adrPelanggan p = LP.firstP;
    while (p) {
        if (p->infoP.namaP == pelanggan) return p;
        p = p->nextP;
    }
    return nullptr;
}

adrMenu searchMenu(listM LM, string menu) {
    adrMenu m = LM.firstM;
    while (m) {
        if (m->infoM.namaM == menu) return m;
        m = m->nextM;
    }
    return nullptr;
}

adrRelasi searchRelasi(listP LP, listM LM, string pelanggan, string menu) {
    adrPelanggan p = searchPelanggan(LP, pelanggan);
    if (!p) return nullptr;
    adrRelasi r = p->pesanan;
    while (r) {
        if (r->pemesan->infoM.namaM == menu) return r;
        r = r->nextR;
    }
    return nullptr;
}

void showPelanggan(listP LP) {
    if (LP.firstP == nullptr) {
        cout << "Belum ada pelanggan." << endl;
        return;
    }
    adrPelanggan p = LP.firstP;
    int i = 1;
    while (p != nullptr) {
        cout << "|=====================================================================|" << endl;
        cout << "|                         Data Pemesan ke-" << i << "                          |" << endl;
        cout << "|=====================================================================|" << endl;
        cout << "| Nama Pelanggan     : " << p->infoP.namaP << endl;
        cout << "| No. Telepon        : " << p->infoP.noTelp << endl;
        cout << "| Alamat             : " << p->infoP.alamat << endl;
        cout << "|---------------------------------------------------------------------|" << endl;
        i++;
        p = p->nextP;
    }
}

void showMenu(listM LM) {
    if (LM.firstM == nullptr) {
        cout << "Belum ada menu." << endl;
        return;
    }
    adrMenu m = LM.firstM;
    int i = 1;
    while (m != nullptr) {
        cout << "|---------------------------------------------------------------------|" << endl;
        cout << "|                       Data Menu ke-" << i << "                              |" << endl;
        cout << "|---------------------------------------------------------------------|" << endl;
        cout << "| ID Menu            : " << m->infoM.ID << endl;
        cout << "| Nama Menu          : " << m->infoM.namaM << endl;
        cout << "| Harga              : " << m->infoM.harga << endl;
        cout << "| Jumlah             : " << m->infoM.jumlah << endl;
        cout << "|---------------------------------------------------------------------|" << endl;
        i++;
        m = m->nextM;
    }
}

void showDataPelangganTertentu(listP LP) {
    string nama;
    cout << "Masukkan nama pelanggan: ";
    getline(cin, nama);
    adrPelanggan p = searchPelanggan(LP, nama);
    if (!p) {
        cout << "Pelanggan tidak ditemukan." << endl;
        return;
    }
    cout << "\n--- Data Pelanggan: " << p->infoP.namaP << " ---" << endl;
    cout << "No. Telepon: " << p->infoP.noTelp << endl;
    cout << "Alamat: " << p->infoP.alamat << endl;

    if (p->pesanan == nullptr) {
        cout << "Belum memesan menu apapun." << endl;
        return;
    }

    cout << "\nDaftar Pesanan:" << endl;
    adrRelasi r = p->pesanan;
    int i = 1;
    while (r) {
        cout << i << ". " << r->pemesan->infoM.namaM << " (Harga: " << r->pemesan->infoM.harga << ")" << endl;
        r = r->nextR;
        i++;
    }
}

void showDataMenuTertentu(listM LM, listP LP) {
    string nama;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "   Masukkan nama menu yang ingin ditampilkan: ";
    cin >> nama;
    adrMenu m = searchMenu(LM, nama);
    if (!m) {
        cout << "    Menu tidak ditemukan." << endl;
        return;
    }
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "|                       Data Menu " << nama << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "| ID Menu            : " << m->infoM.ID << endl;
    cout << "| Nama Menu          : " << m->infoM.namaM << endl;
    cout << "| Harga              : " << m->infoM.harga << endl;
    cout << "| Jumlah             : " << m->infoM.jumlah << endl;
    cout << "|---------------------------------------------------------------------|" << endl;

    bool found = false;
    adrPelanggan p = LP.firstP;
    int i = 1;
    while (p) {
        adrRelasi r = p->pesanan;
        while (r){
            if (r->pemesan == m) {
                cout << "|=====================================================================|" << endl;
                cout << "|                         Data Pemesan ke-" << i << "                           |" << endl;
                cout << "|=====================================================================|" << endl;
                cout << "| Nama Pelanggan     : " << p->infoP.namaP << endl;
                cout << "| No. Telepon        : " << p->infoP.noTelp << endl;
                cout << "| Alamat             : " << p->infoP.alamat << endl;
                cout << "|---------------------------------------------------------------------|" << endl;
                found = true;
                i++;
            }
            r = r->nextR;
        }
        p = p->nextP;
    }
    if (!found) {
        cout << "|---------------------------------------------------------------------|" << endl;
        cout << "   Belum ada yang memesan menu ini." << endl;
        cout << "|---------------------------------------------------------------------|" << endl;
    }
}

void showPelangganDariMenuTertentu(listM LM, listP LP) {
    showDataMenuTertentu(LM, LP); // Sama seperti showDataMenuTertentu
}

void showAllPesananPelanggan(listP LP) {
    adrPelanggan p = LP.firstP;
    bool found = false;
    while (p) {
        if (p->pesanan) {
            found = true;
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "   Pesanan Pelanggan " << p->infoP.namaP << ": "<< endl;
            adrRelasi r = p->pesanan;
            while (r) {
                cout << "     - " << r->pemesan->infoM.namaM << endl;
                r = r->nextR;
            }
        }
        p = p->nextP;
    }
    if (!found) {
        cout << "Belum ada pesanan." << endl;
    }
}

void showAllMenuYangSudahDipesan(listM LM, listP LP) {
    adrMenu m = LM.firstM;
    bool found = false;
    while (m) {
        bool dipesan = false;
        adrPelanggan p = LP.firstP;
        while (p && !dipesan) {
            adrRelasi r = p->pesanan;
            while (r && !dipesan) {
                if (r->pemesan == m) dipesan = true;
                r = r->nextR;
            }
            p = p->nextP;
        }
        if (dipesan) {
            found = true;
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "   - " << m->infoM.namaM << endl;
        }
        m = m->nextM;
        cout << "|---------------------------------------------------------------------|" << endl;
    }
    if (!found) {
        cout << "|---------------------------------------------------------------------|" << endl;
        cout << "   Belum ada menu yang dipesan." << endl;
        cout << "|---------------------------------------------------------------------|" << endl;
    }
}

void countJumlahMenuPadaPelanggan(listP LP) {
    adrPelanggan p = LP.firstP;
    while (p) {
        int count = 0;
        adrRelasi r = p->pesanan;
        while (r) {
            count++;
            r = r->nextR;
        }
        cout << "   - "<< p->infoP.namaP << ": " << count << " Menu" << endl;
        p = p->nextP;
    }
}

void countJumlahPelangganPadaMenu(listM LM, listP LP) {
    adrMenu m = LM.firstM;
    while(m) {
        int count = 0;
        adrPelanggan p = LP.firstP;
        while (p) {
            adrRelasi r = p->pesanan;
            while (r) {
                if (r->pemesan == m) {
                    count++;
                    break;
                }
                r = r->nextR;
            }
            p = p->nextP;
        }
        cout << "   - "<<m->infoM.namaM << ": " << count << " Pelanggan" << endl;
        m = m->nextM;
    }
}

int countJumlahMenuYangTidakDipesan(listM LM, listP LP) {
    int count = 0;
    adrMenu m = LM.firstM;
    while (m) {
        bool dipesan = false;
        adrPelanggan p = LP.firstP;
        while (p && !dipesan) {
            adrRelasi r = p->pesanan;
            while (r && !dipesan) {
                if (r->pemesan == m) dipesan = true;
                r = r->nextR;
            }
            p = p->nextP;
        }
        if (!dipesan) count++;
        m = m->nextM;
    }
    return count;
}

void countJumlahPelangganYangTidakMemesan(listP LP) {
    countJumlahPelangganYangTidakMemesanMenuApapun(LP);
}

int countJumlahPelangganYangTidakMemesanMenuApapun(listP LP) {
    int count = 0;
    adrPelanggan p = LP.firstP;
    while (p) {
        if (p->pesanan == nullptr) count++;
        p = p->nextP;
    }
    return count;
}

void editRelasi(listP &LP, listM &LM, string pelangganLama, string menuLama, string pelangganBaru, string menuBaru){
    adrRelasi r;
    deleteRelasi(LP, LM, pelangganLama, menuLama, r);

    insertRelasi(LP, LM, pelangganBaru, menuBaru);
    cout << "Relasi berhasil diubah!" << endl;
}

void clearScreen(){
    system("cls");
}

int selamatDatang(){
    cout << "|=====================================================================|" << endl;
    cout << "|                      S E L A M A T   D A T A N G                    |" << endl;
    cout << "|                                   D I                               |" << endl;
    cout << "|                  R U M A H   M A K A N   P A D A N G                |" << endl;
    cout << "|=====================================================================|" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "|  1. Penambahan Data                                                 |" << endl;
    cout << "|  2. Menampilkan Data                                                |" << endl;
    cout << "|  3. Menghitung Data                                                 |" << endl;
    cout << "|  4. Menghapus Data                                                  |" << endl;
    cout << "|  5. Edit Pesanan Menu                                               |" << endl;
    cout << "|  0. Exit                                                            |" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "   Pilih Opsi (0/1/2/3/4/5)? ";
    int input;
    cin >> input;
    cout << endl;
    return input;
}

void opsiSelamatDatang(listP &LP, listM &LM) {
    int opsi = selamatDatang();
    while (opsi != 0) {
        switch (opsi) {
        case 1:
            clearScreen();
            opsiPenambahanData(LP, LM);
            break;
        case 2:
            clearScreen();
            opsiTampilanData(LP, LM);
            break;
        case 3:
            clearScreen();
            opsiHitungData(LP, LM);
            break;
        case 4:
            clearScreen();
            opsiHapusData(LP, LM);
            break;
        case 5:
            clearScreen();
            opsiEditData(LP, LM);
            break;
        default:
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "|                               Opsi Invalid                          |" << endl;
            cout << "|---------------------------------------------------------------------|" << endl;
            break;
        }
        if (opsi != 0) {
            cout << "\nTekan Enter untuk kembali ke menu utama...";
            cin.get();
            clearScreen();
            opsi = selamatDatang();
        }
    }
    cout << "|=====================================================================|" << endl;
    cout << "|                 Terima Kasih, Sampai Berjumpa Kembali               |" << endl;
    cout << "|=====================================================================|" << endl;
    clearScreen();
}

int penambahanData() {
    cout << "|=====================================================================|" << endl;
    cout << "|                            PENAMBAHAN DATA                          |" << endl;
    cout << "|=====================================================================|" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "|  1. Masukkan Data Pelanggan                                         |" << endl;
    cout << "|  2. Masukkan Data Menu                                              |" << endl;
    cout << "|  3. Buat Relasi (Pesanan)                                           |" << endl;
    cout << "|  4. Kembali                                                         |" << endl;
    cout << "|  0. Exit                                                            |" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "   Pilih Opsi (0/1/2/3/4)? ";
    int input;
    cin >> input;
    cout << endl;
    return input;
}

void opsiPenambahanData(listP &LP, listM &LM) {
    int opsi;
    do {
        opsi = penambahanData();
        switch (opsi) {
        case 1:
            penambahanDataPelanggan(LP);
            break;
        case 2:
            penambahanDataMenu(LM, LP);
            break;
        case 3: {
            string namaP, namaM;
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "|  Masukkan Nama Pelanggan: ";
            cin.ignore();
            getline(cin, namaP);
            cout << "|  Masukkan Nama Menu     : ";
            getline(cin, namaM);
            cout << "|---------------------------------------------------------------------|" << endl;
            insertRelasi(LP, LM, namaP, namaM);
            break;
        }
        case 4:
            clearScreen();
            return;
        default:
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "|                  Opsi Invalid, Silahkan Coba Lagi                   |" << endl;
            cout << "|---------------------------------------------------------------------|" << endl;
            break;
        }
        if (opsi != 0 && opsi != 4) {
            cout << "\nTekan Enter untuk kembali...";
            cin.get();
            clearScreen();
        }
    } while (opsi != 0);
    cout << "|=====================================================================|" << endl;
    cout << "|                 Terima Kasih, Sampai Berjumpa Kembali               |" << endl;
    cout << "|=====================================================================|" << endl;
    clearScreen();
}

void penambahanDataPelanggan(listP &LP) {
    infotypeP x;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "|  Masukkan Nama Pelanggan     : ";
    cin.ignore();
    getline(cin, x.namaP);
    cout << "|  Masukkan No. Telepon        : ";
    cin >> x.noTelp;
    cin.ignore();
    cout << "|  Masukkan Alamat             : ";
    getline(cin, x.alamat);
    cout << "|---------------------------------------------------------------------|" << endl;
    adrPelanggan p = createElemenPelanggan(x);
    insertPelanggan(LP, p);
}

void penambahanDataMenu(listM &LM, listP &LP) {
    infotypeM x;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "|  Masukkan ID Menu            : ";
    cin.ignore();
    getline(cin, x.ID);
    cout << "|  Masukkan Nama Menu          : ";
    getline(cin, x.namaM);
    cout << "|  Masukkan Harga              : ";
    cin >> x.harga;
    cin.ignore();
    cout << "|  Masukkan Jumlah Ketersediaan: ";
    cin >> x.jumlah;
    cin.ignore();
    cout << "|---------------------------------------------------------------------|" << endl;
    adrMenu m = createElemenMenu(x);
    insertMenu(LP, LM, m);
}

int tampilanData() {
    cout << "|=====================================================================|" << endl;
    cout << "|                             TAMPILAN DATA                           |" << endl;
    cout << "|=====================================================================|" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "|  1. Tampilkan Semua Data Pelanggan                                  |" << endl;
    cout << "|  2. Tampilkan Semua Data Menu                                       |" << endl;
    cout << "|  3. Tampilkan Pesanan dari Seorang Pelanggan                        |" << endl;
    cout << "|  4. Tampilkan Seluruh Pesanan Semua Pelanggan                       |" << endl;
    cout << "|  5. Tampilkan Pemesan dari Suatu Menu                               |" << endl;
    cout << "|  6. Tampilkan Seluruh Menu yang Sudah Dipesan                       |" << endl;
    cout << "|  7. Kembali                                                         |" << endl;
    cout << "|  0. Exit                                                            |" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "   Pilih Opsi (0/1/2/3/4/5/6/7)? ";
    int input;
    cin >> input;
    cout << endl;
    return input;
}

void opsiTampilanData(listP &LP, listM &LM) {
    int opsi;
    do {
        opsi = tampilanData();
        switch (opsi) {
        case 1: showPelanggan(LP);
            cin.get(); break;
        case 2: showMenu(LM);
            cin.get(); break;
        case 3: showDataPelangganTertentu(LP);
            cin.get();  break;
        case 4: showAllPesananPelanggan(LP);
            cin.get();  break;
        case 5: showDataMenuTertentu(LM, LP);
            cin.get();  break;
        case 6: showAllMenuYangSudahDipesan(LM, LP);
            cin.get();  break;
        case 7:
            clearScreen();
            return;
        default:
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "|                  Opsi Invalid, Silahkan Coba Lagi                   |" << endl;
            cout << "|---------------------------------------------------------------------|" << endl;
            cin.get();
            break;
        }
        if (opsi != 0 && opsi != 7) {
            cout << "\nTekan Enter untuk kembali...";
            cin.get();
            clearScreen();
        }
    } while (opsi != 0);
    cout << "|=====================================================================|" << endl;
    cout << "|                 Terima Kasih, Sampai Berjumpa Kembali               |" << endl;
    cout << "|=====================================================================|" << endl;
    clearScreen();
}

int hitungData() {
    cout << "|=====================================================================|" << endl;
    cout << "|                              HITUNG DATA                            |" << endl;
    cout << "|=====================================================================|" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "|  1. Hitung Jumlah Menu yang Dipesan tiap Pelanggan                  |" << endl;
    cout << "|  2. Hitung Jumlah Pelanggan yang Memesan tiap Menu                  |" << endl;
    cout << "|  3. Hitung Jumlah Pelanggan yang Tidak Memesan Apapun               |" << endl;
    cout << "|  4. Hitung Jumlah Menu yang Tidak Dipesan Siapapun                  |" << endl;
    cout << "|  5. Kembali                                                         |" << endl;
    cout << "|  0. Exit                                                            |" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "   Pilih Opsi (0/1/2/3/4/5)? ";
    int input;
    cin >> input;
    cout << endl;
    return input;
}

void opsiHitungData(listP &LP, listM &LM) {
    int opsi;
    do {
        opsi = hitungData();
        switch (opsi) {
        case 1:
            cout << "|---------------------------------------------------------------------|" << endl;
            countJumlahMenuPadaPelanggan(LP);
            cout << "|---------------------------------------------------------------------|" << endl;
            cin.get();
            break;
        case 2:
            cout << "|---------------------------------------------------------------------|" << endl;
            countJumlahPelangganPadaMenu(LM, LP);
            cout << "|---------------------------------------------------------------------|" << endl;
            cin.get();
            break;
        case 3: {
            cout << "|---------------------------------------------------------------------|" << endl;
            int jml1 = countJumlahPelangganYangTidakMemesanMenuApapun(LP);
            cout << "   Pelanggan yang Tidak Memesan Menu Apapun, Berjumlah: " << jml1 << endl;
            cout << "|---------------------------------------------------------------------|" << endl;
            cin.get();
            break;
        }
        case 4: {
            cout << "|---------------------------------------------------------------------|" << endl;
            int jml2 = countJumlahMenuYangTidakDipesan(LM, LP);
            cout << "   Menu yang Tidak Dipesan Oleh Siapapun, Berjumlah: " << jml2 << endl;
            cout << "|---------------------------------------------------------------------|" << endl;
            cin.get();
            break;
        }
        case 5:
            clearScreen();
            return;
        default:
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "|                  Opsi Invalid, Silahkan Coba Lagi                   |" << endl;
            cout << "|---------------------------------------------------------------------|" << endl;
            break;
        }
        if (opsi != 0 && opsi != 5) {
            cout << "\nTekan Enter untuk kembali...";
            cin.get();
            clearScreen();
        }
    } while (opsi != 0);
    cout << "|=====================================================================|" << endl;
    cout << "|                 Terima Kasih, Sampai Berjumpa Kembali               |" << endl;
    cout << "|=====================================================================|" << endl;
    clearScreen();
}

int hapusData() {
    cout << "|=====================================================================|" << endl;
    cout << "|                              HAPUS DATA                             |" << endl;
    cout << "|=====================================================================|" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "|  1. Hapus Data Pelanggan                                            |" << endl;
    cout << "|  2. Hapus Data Menu                                                 |" << endl;
    cout << "|  3. Hapus Data Relasi                                               |" << endl;
    cout << "|  4. Kembali                                                         |" << endl;
    cout << "|  0. Exit                                                            |" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "   Pilih Opsi (0/1/2/3/4)? ";
    int input;
    cin >> input;
    cout << endl;
    return input;
}

void opsiHapusData(listP &LP, listM &LM) {
    int opsi;
    do {
        opsi = hapusData();
        switch (opsi) {
        case 1: {
            string pelanggan;
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "   Masukkan Nama Pelanggan yang Ingin Dihapus: ";
            cin.ignore();
            getline(cin, pelanggan);
            adrPelanggan p;
            deletePelanggan(LP, LM, pelanggan, p);
            break;
        }
        case 2: {
            string menu;
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "   Masukkan Nama Menu yang Ingin Dihapus: ";
            cin.ignore();
            getline(cin, menu);
            adrMenu m;
            deleteMenu(LP, LM, menu, m);
            break;
        }
        case 3: {
            string pelanggan, menu;
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "   Masukkan Nama Pelanggan yang Ingin Membatalkan Pesanan: ";
            cin.ignore();
            getline(cin, pelanggan);
            cout << "   Masukkan Nama Menu yang Dipesan Oleh Pelanggan " << pelanggan << ": ";
            getline(cin, menu);
            adrRelasi r;
            deleteRelasi(LP, LM, pelanggan, menu, r);
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "   Pesanan Pelanggan " << pelanggan << " pada menu " << menu << " Sudah Dibatalkan" << endl;
            cout << "|---------------------------------------------------------------------|" << endl;
            break;
        }
        case 4:
            clearScreen();
            return;
        default:
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "|                  Opsi Invalid, Silahkan Coba Lagi                   |" << endl;
            cout << "|---------------------------------------------------------------------|" << endl;
            break;
        }
        if (opsi != 0 && opsi != 4) {
            cout << "\nTekan Enter untuk kembali...";
            cin.get();
            clearScreen();
        }
    } while (opsi != 0);
    cout << "|=====================================================================|" << endl;
    cout << "|                 Terima Kasih, Sampai Berjumpa Kembali               |" << endl;
    cout << "|=====================================================================|" << endl;
    clearScreen();
}

int editData() {
    cout << "|=====================================================================|" << endl;
    cout << "|                               EDIT DATA                             |" << endl;
    cout << "|=====================================================================|" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "|  1. Edit Pesanan Pelanggan (Ganti Menu)                             |" << endl;
    cout << "|  2. Kembali                                                         |" << endl;
    cout << "|  0. Exit                                                            |" << endl;
    cout << "|---------------------------------------------------------------------|" << endl;
    cout << "   Pilih Opsi (0/1/2)? ";
    int input;
    cin >> input;
    cout << endl;
    return input;
}

void opsiEditData(listP &LP, listM &LM) {
    int opsi;
    do {
        opsi = editData();
        if (opsi == 1) {
            string namaP, menuLama, menuBaru;
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "   Masukkan Nama Pelanggan       : ";
            cin.ignore();
            getline(cin, namaP);
            cout << "   Masukkan Nama Menu Lama       : ";
            getline(cin, menuLama);
            cout << "   Masukkan Nama Menu Baru       : ";
            getline(cin, menuBaru);
            cout << "|---------------------------------------------------------------------|" << endl;
            // Asumsi fungsi editRelasi menerima 3 string: pelanggan, menuLama, menuBaru
            editRelasi(LP, LM, namaP, menuLama, namaP, menuBaru);
        } else if (opsi == 2) {
            clearScreen();
            return;
        } else if (opsi != 0) {
            cout << "|---------------------------------------------------------------------|" << endl;
            cout << "|                  Opsi Invalid, Silahkan Coba Lagi                   |" << endl;
            cout << "|---------------------------------------------------------------------|" << endl;
        }
        if (opsi != 0 && opsi != 2) {
            cout << "\nTekan Enter untuk kembali...";
            cin.get();
            clearScreen();
        }
    } while (opsi != 0);
    cout << "|=====================================================================|" << endl;
    cout << "|                 Terima Kasih, Sampai Berjumpa Kembali               |" << endl;
    cout << "|=====================================================================|" << endl;
    clearScreen();
}
