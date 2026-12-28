#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>
#include <string>
using namespace std;
struct InfoParent {
    int    idNota;
    string namaPelanggan;
    string status;
};

struct InfoChild {
    string jenisPakaian;
    string layanan;
    int    jumlah;
    int    hargaSatuan;
};

struct ElmChild;
struct ElmParent;
typedef ElmChild*  adrChild;
typedef ElmParent* adrParent;

struct ElmChild {
    InfoChild info;
    adrChild  next;
    adrChild  prev;
};

struct ListChild {
    adrChild first;
    adrChild last;
};

struct ElmParent {
    InfoParent info;
    adrParent  next;
    adrParent  prev;
    ListChild  child;
};

struct ListParent {
    adrParent first;
    adrParent last;
};

void bersihkanLayar();
void jeda();
void garis();
void cetakTengah(string teks);
void cetakBlok(string teks);
void cetakTeks(string teks);
string inputString(string teks);
int inputInt(string teks, int minimum);
int inputIntRange(string teks, int minimum, int maksimum);
void tampilMenu();

void createList(ListParent &L);
void createListChild(ListChild &LC);
bool isEmptyParent(ListParent L);
bool isEmptyChild(ListChild LC);

adrParent createParent(int idNota, string namaPelanggan, string status);
bool insertParent(ListParent &L, adrParent P);
bool deleteParent(ListParent &L, int idNota);
adrParent findParent(ListParent L, int idNota);
void printParent(ListParent L);

adrChild createChild(string jenisPakaian, string layanan, int jumlah, int hargaSatuan);
bool insertChild(adrParent P, adrChild C);
bool deleteChild(adrParent P, int posisi);
adrChild findChild(adrParent P, string keyword);
void printChild(adrParent P);

void printAll(ListParent L);

bool tambahNota(ListParent &L, int idNota, string namaPelanggan, string status);
bool tambahItem(ListParent &L, int idNota, string jenisPakaian, string layanan, int jumlah, int hargaSatuan);
void muatDataDummy(ListParent &L);
adrParent pilihNota(ListParent L, string teks);
bool deleteChildByItem(adrParent P, string keyword);
bool editStatusNota(adrParent P, string statusBaru);
bool editItem(adrParent P, int posisi, string jenisBaru, string layananBaru, int jumlahBaru, int hargaBaru);
void sortParentByTotal(ListParent &L);
int countParent(ListParent L);
int countChild(adrParent P);
int totalPcs(adrParent P);
int totalTagihan(adrParent P);
adrChild  getChildAt(adrParent P, int posisi);
void findParentByNama(ListParent L, string keyword);
void findChildAll(ListParent L, string keyword);
void rekap(ListParent L);
void deleteAll(ListParent &L);

#endif // MLL_H_INCLUDED
