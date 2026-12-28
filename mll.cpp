#include "mll.h"
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

void bersihkanLayar() {
    system("cls");
}

void jeda() {
    cout << "\n";
    cetakTeks("Tekan Enter untuk kembali ke menu...");
    string temp;
    getline(cin, temp);
}

void garis() {
    cetakTengah("------------------------------------------------------");
}

void cetakTengah(string teks) {
    int lebarLayar = 80;
    int pad = (lebarLayar - (int)teks.size()) / 2;
    if (pad < 0) pad = 0;
    cout << string(pad, ' ') << teks << "\n";
}

void cetakBlok(string teks) {
    int marginBlok = 13;
    cout << string(marginBlok, ' ') << teks << "\n";
}

void cetakTeks(string teks) {
    int marginBlok = 13;
    cout << string(marginBlok, ' ') << teks;
}

string trim(string s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

string bacaBaris(string teks) {
    cetakTeks(teks);
    string s;
    if (!getline(cin, s)) {
        exit(0);
    }
    return trim(s);
}

string inputString(string teks) {
    string s;
    do {
        s = bacaBaris(teks);
        if (s.empty()) cetakBlok("[!] Input tidak boleh kosong.");
    } while (s.empty());
    return s;
}

bool ubahKeInt(string s, int &hasil) {
    if (s.empty()) return false;
    size_t mulai = 0;
    bool negatif = false;
    if (s[0] == '-') {
        negatif = true;
        mulai = 1;
    }
    if (mulai == s.size()) return false;
    long long angka = 0;
    for (size_t i = mulai; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        angka = angka * 10 + (s[i] - '0');
        if (angka > 2147483647) return false;
    }
    hasil = negatif ? -(int)angka : (int)angka;
    return true;
}

int inputInt(string teks, int minimum) {
    while (true) {
        string s = bacaBaris(teks);
        int v = 0;
        if (!ubahKeInt(s, v)) {
            cetakBlok("[!] Masukkan angka bulat yang valid.");
            continue;
        }
        if (v < minimum) {
            cetakBlok("[!] Nilai minimal " + to_string(minimum) + ".");
            continue;
        }
        return v;
    }
}

int inputIntRange(string teks, int minimum, int maksimum) {
    while (true) {
        int v = inputInt(teks, minimum);
        if (v > maksimum) {
            cetakBlok("[!] Pilih angka antara " + to_string(minimum) + " sampai " + to_string(maksimum) + ".");
            continue;
        }
        return v;
    }
}

void tampilMenu() {
    cout << "\n";
    cetakTengah("======================================================");
    cetakTengah("LAUNDRY ORDER & ITEM MANAGEMENT");
    cetakTengah("======================================================");
    cetakTengah("======================================================");
    cetakBlok("--- NOTA PELANGGAN ---");
    cetakBlok(" 1. Tambah nota pelanggan");
    cetakBlok(" 2. Tampilkan semua nota");
    cetakBlok(" 3. Cari nota (berdasarkan ID)");
    cetakBlok(" 4. Hapus nota");
    cetakBlok("--- RINCIAN CUCIAN ---");
    cetakBlok(" 5. Tambah rincian cucian pada nota");
    cetakBlok(" 6. Tampilkan rincian cucian sebuah nota");
    cetakBlok(" 7. Cari rincian cucian (jenis pakaian / layanan)");
    cetakBlok(" 8. Hapus rincian cucian dari nota");
    cetakBlok("-----------------------------------------------------");
    cetakBlok(" 9. Tampilkan SEMUA data (nota + rincian cucian)");
    cetakBlok("10. Ubah status nota (Proses / Selesai / Diambil)");
    cetakBlok("11. Edit rincian cucian");
    cetakBlok("12. Cari nota berdasarkan nama pelanggan");
    cetakBlok("13. Urutkan nota berdasarkan total tagihan tertinggi");
    cetakBlok("14. Rekapitulasi data");
    cetakBlok(" 0. Keluar");
    cetakTengah("======================================================");
}

string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = (char)(s[i] - 'A' + 'a');
        }
    }
    return s;
}

void createList(ListParent &L) {
    L.first = NULL;
    L.last  = NULL;
}

void createListChild(ListChild &LC) {
    LC.first = NULL;
    LC.last  = NULL;
}

bool isEmptyParent(ListParent L) {
    return L.first == NULL;
}

bool isEmptyChild(ListChild LC) {
    return LC.first == NULL;
}

adrParent createParent(int idNota, string namaPelanggan, string status) {
    adrParent P = new ElmParent;
    P->info.idNota        = idNota;
    P->info.namaPelanggan = namaPelanggan;
    P->info.status        = status;
    P->next = NULL;
    P->prev = NULL;
    createListChild(P->child);
    return P;
}

bool insertParent(ListParent &L, adrParent P) {
    if (P == NULL) return false;
    if (findParent(L, P->info.idNota) != NULL) return false;

    if (isEmptyParent(L)) {
        L.first = P;
        L.last  = P;
    } else {
        P->prev      = L.last;
        L.last->next = P;
        L.last       = P;
    }
    return true;
}

bool deleteParent(ListParent &L, int idNota) {
    if (isEmptyParent(L)) return false;

    adrParent P = findParent(L, idNota);
    if (P == NULL) return false;

    if (P == L.first && P == L.last) {
        L.first = NULL;
        L.last  = NULL;
    } else if (P == L.first) {
        L.first       = P->next;
        L.first->prev = NULL;
    } else if (P == L.last) {
        L.last        = P->prev;
        L.last->next  = NULL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }

    adrChild C = P->child.first;
    while (C != NULL) {
        adrChild temp = C;
        C = C->next;
        delete temp;
    }
    P->child.first = NULL;
    P->child.last  = NULL;

    delete P;
    return true;
}

adrParent findParent(ListParent L, int idNota) {
    adrParent P = L.first;
    while (P != NULL) {
        if (P->info.idNota == idNota) return P;
        P = P->next;
    }
    return NULL;
}

void printParent(ListParent L) {
    if (isEmptyParent(L)) {
        cetakBlok("[!] Belum ada nota (Parent List kosong).");
        return;
    }
    adrParent P = L.first;
    int no = 1;
    while (P != NULL) {
        string baris = to_string(no) + ". ID: " + to_string(P->info.idNota)
                     + " | Pelanggan: " + P->info.namaPelanggan
                     + " | Status: " + P->info.status
                     + " | Total: Rp" + to_string(totalTagihan(P));
        cetakBlok(baris);
        P = P->next;
        no++;
    }
}

adrChild createChild(string jenisPakaian, string layanan, int jumlah, int hargaSatuan) {
    adrChild C = new ElmChild;
    C->info.jenisPakaian = jenisPakaian;
    C->info.layanan      = layanan;
    C->info.jumlah       = jumlah;
    C->info.hargaSatuan  = hargaSatuan;
    C->next = NULL;
    C->prev = NULL;
    return C;
}

bool insertChild(adrParent P, adrChild C) {
    if (P == NULL || C == NULL) return false;

    if (isEmptyChild(P->child)) {
        P->child.first = C;
        P->child.last  = C;
    } else {
        C->prev             = P->child.last;
        P->child.last->next = C;
        P->child.last       = C;
    }
    return true;
}

void unlinkAndDeleteChild(adrParent P, adrChild C) {
    if (C == P->child.first && C == P->child.last) {
        P->child.first = NULL;
        P->child.last  = NULL;
    } else if (C == P->child.first) {
        P->child.first       = C->next;
        P->child.first->prev = NULL;
    } else if (C == P->child.last) {
        P->child.last        = C->prev;
        P->child.last->next  = NULL;
    } else {
        C->prev->next = C->next;
        C->next->prev = C->prev;
    }
    delete C;
}

bool deleteChild(adrParent P, int posisi) {
    if (P == NULL) return false;
    if (isEmptyChild(P->child)) return false;
    if (posisi < 1) return false;

    adrChild C = P->child.first;
    int i = 1;
    while (C != NULL && i < posisi) {
        C = C->next;
        i++;
    }
    if (C == NULL) return false;

    unlinkAndDeleteChild(P, C);
    return true;
}

adrChild findChild(adrParent P, string keyword) {
    if (P == NULL) return NULL;
    string key = toLower(keyword);
    adrChild C = P->child.first;
    while (C != NULL) {
        bool cocokJenis   = toLower(C->info.jenisPakaian).find(key) != string::npos;
        bool cocokLayanan = toLower(C->info.layanan).find(key) != string::npos;
        if (cocokJenis || cocokLayanan) return C;
        C = C->next;
    }
    return NULL;
}

void printChild(adrParent P) {
    if (P == NULL) {
        cetakBlok("[!] Nota tidak ditemukan.");
        return;
    }
    if (isEmptyChild(P->child)) {
        cetakBlok("    (belum ada rincian cucian pada nota ID " + to_string(P->info.idNota) + ")");
        return;
    }
    adrChild C = P->child.first;
    int no = 1;
    while (C != NULL) {
        int subtotal = C->info.jumlah * C->info.hargaSatuan;
        string baris = "    " + to_string(no) + ". " + C->info.jenisPakaian
                     + " (" + to_string(C->info.jumlah) + " pcs) - " + C->info.layanan
                     + " | Rp" + to_string(C->info.hargaSatuan) + "/pcs = Rp" + to_string(subtotal);
        cetakBlok(baris);
        C = C->next;
        no++;
    }
}

void printAll(ListParent L) {
    cout << "\n";
    cetakTengah("======================================================");
    cetakTengah("SELURUH DATA NOTA & RINCIAN CUCIAN");
    cetakTengah("======================================================");
    if (isEmptyParent(L)) {
        cetakTengah("[!] Data kosong. Belum ada nota.");
        cetakTengah("======================================================");
        return;
    }
    adrParent P = L.first;
    int no = 1;
    while (P != NULL) {
        string baris = "[" + to_string(no) + "] NOTA ID: " + to_string(P->info.idNota)
                     + " | " + P->info.namaPelanggan
                     + " | Status: " + P->info.status
                     + " | Total: Rp" + to_string(totalTagihan(P));
        cetakBlok(baris);
        printChild(P);
        cetakTengah("------------------------------------------------------");
        P = P->next;
        no++;
    }
}

bool tambahNota(ListParent &L, int idNota, string namaPelanggan, string status) {
    adrParent P = createParent(idNota, namaPelanggan, status);
    if (!insertParent(L, P)) {
        delete P;
        return false;
    }
    return true;
}

bool tambahItem(ListParent &L, int idNota, string jenisPakaian, string layanan, int jumlah, int hargaSatuan) {
    adrParent P = findParent(L, idNota);
    if (P == NULL) return false;
    adrChild C = createChild(jenisPakaian, layanan, jumlah, hargaSatuan);
    if (!insertChild(P, C)) {
        delete C;
        return false;
    }
    return true;
}

void muatDataDummy(ListParent &L) {
    tambahNota(L, 1, "Fahri McCartney", "Proses");
    tambahNota(L, 2, "Nopal Santolo", "Selesai");
    tambahNota(L, 3, "Acong Darsono", "Diambil");
    tambahNota(L, 4, "Kurt Cobain", "Proses");

    tambahItem(L, 1, "Kaos", "Cuci Setrika", 5, 4000);
    tambahItem(L, 1, "Jaket", "Cuci Kering", 2, 10000);
    tambahItem(L, 2, "Kemeja", "Cuci Setrika", 4, 5000);
    tambahItem(L, 2, "Celana Jeans", "Setrika Saja", 2, 4000);
    tambahItem(L, 2, "Bed Cover", "Cuci Satuan", 1, 25000);
    tambahItem(L, 3, "Kaos", "Cuci Express", 3, 5000);
    tambahItem(L, 3, "Sepatu", "Cuci Satuan", 1, 20000);
}

adrParent pilihNota(ListParent L, string teks) {
    if (isEmptyParent(L)) {
        cetakBlok("[!] Belum ada nota (Parent List kosong).");
        return NULL;
    }
    printParent(L);
    garis();
    int id = inputInt(teks, 1);
    adrParent P = findParent(L, id);
    if (P == NULL) {
        cetakBlok("[!] Nota dengan ID " + to_string(id) + " tidak ditemukan.");
    }
    return P;
}

bool deleteChildByItem(adrParent P, string keyword) {
    if (P == NULL || isEmptyChild(P->child)) return false;
    adrChild C = findChild(P, keyword);
    if (C == NULL) return false;
    unlinkAndDeleteChild(P, C);
    return true;
}

bool editStatusNota(adrParent P, string statusBaru) {
    if (P == NULL) return false;
    P->info.status = statusBaru;
    return true;
}

bool editItem(adrParent P, int posisi, string jenisBaru, string layananBaru, int jumlahBaru, int hargaBaru) {
    adrChild C = getChildAt(P, posisi);
    if (C == NULL) return false;
    C->info.jenisPakaian = jenisBaru;
    C->info.layanan      = layananBaru;
    C->info.jumlah       = jumlahBaru;
    C->info.hargaSatuan  = hargaBaru;
    return true;
}

void sortParentByTotal(ListParent &L) {
    if (isEmptyParent(L) || L.first == L.last) return;

    bool swapped;
    do {
        swapped = false;
        adrParent curr = L.first;
        while (curr != NULL && curr->next != NULL) {
            adrParent nxt = curr->next;
            if (totalTagihan(curr) < totalTagihan(nxt)) {
                adrParent prevNode = curr->prev;
                adrParent nextNode = nxt->next;

                if (prevNode != NULL) prevNode->next = nxt;
                else L.first = nxt;

                if (nextNode != NULL) nextNode->prev = curr;
                else L.last = curr;

                nxt->prev  = prevNode;
                nxt->next  = curr;
                curr->prev = nxt;
                curr->next = nextNode;

                swapped = true;
            } else {
                curr = curr->next;
            }
        }
    } while (swapped);
}

int countParent(ListParent L) {
    int n = 0;
    adrParent P = L.first;
    while (P != NULL) { n++; P = P->next; }
    return n;
}

int countChild(adrParent P) {
    if (P == NULL) return 0;
    int n = 0;
    adrChild C = P->child.first;
    while (C != NULL) { n++; C = C->next; }
    return n;
}

int totalPcs(adrParent P) {
    if (P == NULL) return 0;
    int total = 0;
    adrChild C = P->child.first;
    while (C != NULL) {
        total += C->info.jumlah;
        C = C->next;
    }
    return total;
}

int totalTagihan(adrParent P) {
    if (P == NULL) return 0;
    int total = 0;
    adrChild C = P->child.first;
    while (C != NULL) {
        total += C->info.jumlah * C->info.hargaSatuan;
        C = C->next;
    }
    return total;
}

adrChild getChildAt(adrParent P, int posisi) {
    if (P == NULL || posisi < 1) return NULL;
    adrChild C = P->child.first;
    int i = 1;
    while (C != NULL && i < posisi) { C = C->next; i++; }
    return C;
}

void findParentByNama(ListParent L, string keyword) {
    if (isEmptyParent(L)) {
        cetakBlok("[!] Belum ada nota (Parent List kosong).");
        return;
    }
    string key = toLower(keyword);
    bool ketemu = false;
    adrParent P = L.first;
    while (P != NULL) {
        if (toLower(P->info.namaPelanggan).find(key) != string::npos) {
            string baris = "- ID: " + to_string(P->info.idNota)
                         + " | " + P->info.namaPelanggan
                         + " | Status: " + P->info.status
                         + " | Total: Rp" + to_string(totalTagihan(P));
            cetakBlok(baris);
            ketemu = true;
        }
        P = P->next;
    }
    if (!ketemu) cetakBlok("[!] Tidak ada nota dengan nama \"" + keyword + "\".");
}

void findChildAll(ListParent L, string keyword) {
    if (isEmptyParent(L)) {
        cetakBlok("[!] Belum ada nota (Parent List kosong).");
        return;
    }
    string key = toLower(keyword);
    bool ketemu = false;
    adrParent P = L.first;
    while (P != NULL) {
        adrChild C = P->child.first;
        int pos = 1;
        while (C != NULL) {
            bool cocokJenis   = toLower(C->info.jenisPakaian).find(key) != string::npos;
            bool cocokLayanan = toLower(C->info.layanan).find(key) != string::npos;
            if (cocokJenis || cocokLayanan) {
                int subtotal = C->info.jumlah * C->info.hargaSatuan;
                string baris = "- Nota ID " + to_string(P->info.idNota)
                             + " (item ke-" + to_string(pos) + "): "
                             + C->info.jenisPakaian + " (" + to_string(C->info.jumlah) + " pcs) - "
                             + C->info.layanan + " = Rp" + to_string(subtotal);
                cetakBlok(baris);
                ketemu = true;
            }
            C = C->next;
            pos++;
        }
        P = P->next;
    }
    if (!ketemu) cetakBlok("[!] Tidak ada rincian cucian dengan kata kunci \"" + keyword + "\".");
}

void rekap(ListParent L) {
    cout << "\n";
    cetakTengah("======================================================");
    cetakTengah("REKAPITULASI DATA LAUNDRY");
    cetakTengah("======================================================");
    if (isEmptyParent(L)) {
        cetakTengah("[!] Data kosong. Belum ada nota.");
        cetakTengah("======================================================");
        return;
    }
    int totalNota = 0, totalJenisItem = 0, semuaPcs = 0, totalPendapatan = 0;
    int jumlahProses = 0, jumlahSelesai = 0, jumlahDiambil = 0;
    adrParent tertinggi = L.first;

    adrParent P = L.first;
    while (P != NULL) {
        totalNota++;
        totalJenisItem += countChild(P);
        semuaPcs += totalPcs(P);
        int tagihan = totalTagihan(P);
        totalPendapatan += tagihan;
        if (tagihan > totalTagihan(tertinggi)) tertinggi = P;

        string st = toLower(P->info.status);
        if (st == "proses") jumlahProses++;
        else if (st == "selesai") jumlahSelesai++;
        else if (st == "diambil") jumlahDiambil++;

        P = P->next;
    }
    cetakBlok("Total nota         : " + to_string(totalNota));
    cetakBlok("Total rincian item : " + to_string(totalJenisItem) + " jenis (" + to_string(semuaPcs) + " pcs)");
    cetakBlok("Total pendapatan   : Rp" + to_string(totalPendapatan));
    cetakBlok("Status Proses      : " + to_string(jumlahProses));
    cetakBlok("Status Selesai     : " + to_string(jumlahSelesai));
    cetakBlok("Status Diambil     : " + to_string(jumlahDiambil));
    cetakBlok("Tagihan tertinggi  : ID " + to_string(tertinggi->info.idNota)
              + " - " + tertinggi->info.namaPelanggan
              + " (Rp" + to_string(totalTagihan(tertinggi)) + ")");
    cout << "\n";
    cetakBlok("Rincian per nota:");
    P = L.first;
    while (P != NULL) {
        cetakBlok("- ID " + to_string(P->info.idNota) + " (" + P->info.namaPelanggan + "): "
                  + to_string(countChild(P)) + " jenis (" + to_string(totalPcs(P))
                  + " pcs), Rp" + to_string(totalTagihan(P)));
        P = P->next;
    }
    cetakTengah("======================================================");
}

void deleteAll(ListParent &L) {
    while (!isEmptyParent(L)) {
        deleteParent(L, L.first->info.idNota);
    }
}
