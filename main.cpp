#include "mll.h"
#include <iostream>
#include <string>
#include <cstdlib>
int main() {
    ListParent L;
    createList(L);
    muatDataDummy(L);

    string keterangan = "";
    int pilih = -1;

    while (pilih != 0) {
        bersihkanLayar();
        tampilMenu();
        if (!keterangan.empty()) {
            cetakTengah(keterangan);
            keterangan = "";
        }
        pilih = inputInt("Pilih menu: ", 0);
        cout << "\n";

        if (pilih == 1) {
            int id = inputInt("ID nota (angka > 0) : ", 1);
            if (findParent(L, id) != NULL) {
                cetakBlok("[!] Gagal: ID nota " + to_string(id) + " sudah digunakan.");
                jeda();
            } else {
                string nama = inputString("Nama pelanggan      : ");
                cetakBlok("Status awal: 1. Proses | 2. Selesai | 3. Diambil");
                int st = inputIntRange("Pilih status (1-3)  : ", 1, 3);
                string status = (st == 1) ? "Proses" : ((st == 2) ? "Selesai" : "Diambil");
                if (tambahNota(L, id, nama, status))
                    keterangan = "Nota ID " + to_string(id) + " berhasil ditambahkan.";
                else {
                    cetakBlok("[!] Gagal menambahkan nota.");
                    jeda();
                }
            }
        } else if (pilih == 2) {
            printParent(L);
            jeda();
        } else if (pilih == 3) {
            if (isEmptyParent(L)) {
                cetakBlok("[!] Belum ada nota (Parent List kosong).");
            } else {
                int id = inputInt("ID nota yang dicari: ", 1);
                adrParent P = findParent(L, id);
                if (P == NULL) {
                    cetakBlok("[!] Nota dengan ID " + to_string(id) + " tidak ditemukan.");
                } else {
                    cetakBlok("Ditemukan:");
                    cetakBlok("ID: " + to_string(P->info.idNota)
                              + " | Pelanggan: " + P->info.namaPelanggan
                              + " | Status: " + P->info.status
                              + " | Total: Rp" + to_string(totalTagihan(P)));
                }
            }
            jeda();
        } else if (pilih == 4) {
            adrParent P = pilihNota(L, "ID nota yang dihapus: ");
            if (P != NULL) {
                int id = P->info.idNota;
                int jml = countChild(P);
                if (deleteParent(L, id))
                    keterangan = "Nota ID " + to_string(id) + " beserta " + to_string(jml) + " rincian cucian berhasil dihapus.";
            } else {
                jeda();
            }
        } else if (pilih == 5) {
            adrParent P = pilihNota(L, "ID nota tujuan        : ");
            if (P != NULL) {
                string jenis   = inputString("Jenis pakaian (cth: Kaos/Jaket) : ");
                string layanan = inputString("Jenis layanan (cth: Cuci Kering): ");
                int jumlah     = inputInt("Jumlah (pcs)                    : ", 1);
                int harga      = inputInt("Harga per pcs (Rp)              : ", 0);
                adrChild C = createChild(jenis, layanan, jumlah, harga);
                if (insertChild(P, C))
                    keterangan = jenis + " (" + to_string(jumlah) + " pcs) berhasil ditambahkan ke nota ID " + to_string(P->info.idNota) + ".";
                else {
                    delete C;
                    cetakBlok("[!] Gagal menambahkan rincian cucian.");
                    jeda();
                }
            } else {
                jeda();
            }
        } else if (pilih == 6) {
            adrParent P = pilihNota(L, "ID nota: ");
            if (P != NULL) {
                cetakBlok("Nota ID " + to_string(P->info.idNota) + " - " + P->info.namaPelanggan
                          + " | Total: Rp" + to_string(totalTagihan(P)));
                printChild(P);
            }
            jeda();
        } else if (pilih == 7) {
            if (isEmptyParent(L)) {
                cetakBlok("[!] Belum ada nota (Parent List kosong).");
            } else {
                cetakBlok("1. Cari pada satu nota");
                cetakBlok("2. Cari pada semua nota");
                int mode = inputIntRange("Pilih (1/2): ", 1, 2);
                string key = inputString("Kata kunci (jenis pakaian / layanan): ");
                if (mode == 1) {
                    adrParent P = pilihNota(L, "ID nota: ");
                    if (P != NULL) {
                        adrChild C = findChild(P, key);
                        if (C == NULL)
                            cetakBlok("[!] Rincian \"" + key + "\" tidak ditemukan pada nota ID " + to_string(P->info.idNota) + ".");
                        else {
                            int subtotal = C->info.jumlah * C->info.hargaSatuan;
                            cetakBlok(C->info.jenisPakaian + " (" + to_string(C->info.jumlah) + " pcs) - "
                                      + C->info.layanan + " | Rp" + to_string(C->info.hargaSatuan)
                                      + "/pcs = Rp" + to_string(subtotal));
                        }
                    }
                } else {
                    findChildAll(L, key);
                }
            }
            jeda();
        } else if (pilih == 8) {
            adrParent P = pilihNota(L, "ID nota: ");
            if (P == NULL) {
                jeda();
            } else if (isEmptyChild(P->child)) {
                cetakBlok("[!] Nota ID " + to_string(P->info.idNota) + " belum memiliki rincian cucian.");
                jeda();
            } else {
                printChild(P);
                garis();
                cetakBlok("1. Hapus berdasarkan nomor urut item");
                cetakBlok("2. Hapus berdasarkan jenis pakaian / layanan");
                int mode = inputIntRange("Pilih metode hapus (1/2): ", 1, 2);
                if (mode == 1) {
                    int pos = inputInt("Nomor item yang dihapus: ", 1);
                    adrChild C = getChildAt(P, pos);
                    if (C == NULL) {
                        cetakBlok("[!] Nomor item " + to_string(pos) + " tidak ada.");
                        jeda();
                    } else {
                        string jenis = C->info.jenisPakaian;
                        if (deleteChild(P, pos))
                            keterangan = "Item \"" + jenis + "\" berhasil dihapus.";
                    }
                } else {
                    string key = inputString("Jenis pakaian / layanan yang dihapus: ");
                    if (deleteChildByItem(P, key))
                        keterangan = "Item \"" + key + "\" pada nota ID " + to_string(P->info.idNota) + " berhasil dihapus.";
                    else {
                        cetakBlok("[!] Item \"" + key + "\" tidak ditemukan pada nota ID " + to_string(P->info.idNota) + ".");
                        jeda();
                    }
                }
            }
        } else if (pilih == 9) {
            printAll(L);
            jeda();
        } else if (pilih == 10) {
            adrParent P = pilihNota(L, "ID nota yang diubah statusnya: ");
            if (P != NULL) {
                cetakBlok("Status lama: " + P->info.status);
                cetakBlok("Status baru: 1. Proses | 2. Selesai | 3. Diambil");
                int st = inputIntRange("Pilih status (1-3): ", 1, 3);
                string statusBaru = (st == 1) ? "Proses" : ((st == 2) ? "Selesai" : "Diambil");
                if (editStatusNota(P, statusBaru))
                    keterangan = "Status nota ID " + to_string(P->info.idNota) + " diubah menjadi " + statusBaru + ".";
            } else {
                jeda();
            }
        } else if (pilih == 11) {
            adrParent P = pilihNota(L, "ID nota: ");
            if (P == NULL) {
                jeda();
            } else if (isEmptyChild(P->child)) {
                cetakBlok("[!] Nota ID " + to_string(P->info.idNota) + " belum memiliki rincian cucian.");
                jeda();
            } else {
                printChild(P);
                garis();
                int pos = inputInt("Nomor item yang diedit   : ", 1);
                adrChild C = getChildAt(P, pos);
                if (C == NULL) {
                    cetakBlok("[!] Nomor item " + to_string(pos) + " tidak ada.");
                    jeda();
                } else {
                    string jenisBaru   = inputString("Jenis pakaian baru       : ");
                    string layananBaru = inputString("Layanan baru             : ");
                    int jumlahBaru     = inputInt("Jumlah baru (pcs)        : ", 1);
                    int hargaBaru      = inputInt("Harga per pcs baru (Rp)  : ", 0);
                    if (editItem(P, pos, jenisBaru, layananBaru, jumlahBaru, hargaBaru))
                        keterangan = "Rincian cucian berhasil diperbarui.";
                }
            }
        } else if (pilih == 12) {
            if (isEmptyParent(L)) {
                cetakBlok("[!] Belum ada nota (Parent List kosong).");
            } else {
                string key = inputString("Kata kunci nama pelanggan: ");
                findParentByNama(L, key);
            }
            jeda();
        } else if (pilih == 13) {
            if (isEmptyParent(L)) {
                cetakBlok("[!] Belum ada nota (Parent List kosong).");
            } else {
                sortParentByTotal(L);
                cetakBlok("Nota berhasil diurutkan dari total tagihan tertinggi:");
                printParent(L);
            }
            jeda();
        } else if (pilih == 14) {
            rekap(L);
            jeda();
        } else if (pilih == 0) {
            cetakTengah("Terima kasih. Program selesai.");
        } else {
            keterangan = "[!] Menu tidak tersedia. Pilih 0 - 14.";
        }
    }

    deleteAll(L);
    return 0;
}
