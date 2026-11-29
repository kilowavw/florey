#include <iostream>
#include "header.h"

using namespace std;

int main() {
    list L;
    createList(L);
    int pilihan = -1;

    cout << "Gunakan tanda hubung untuk teks dengan beberapa kata." << endl;
    cout << "Contoh: Tanaman-Hias" << endl;

    while (pilihan != 0) {
        cout << "\n=== FLOREY: PLANT COLLECTION SYSTEM ===" << endl;
        cout << "1. Tambah Kategori" << endl;
        cout << "2. Hapus Kategori" << endl;
        cout << "3. Cari Kategori berdasarkan ID" << endl;
        cout << "4. Cari Kategori berdasarkan Nama" << endl;
        cout << "5. Tampilkan Semua Kategori" << endl;
        cout << "6. Tambah Tanaman ke Kategori" << endl;
        cout << "7. Hapus Tanaman dari Kategori" << endl;
        cout << "8. Cari Tanaman berdasarkan ID" << endl;
        cout << "9. Cari Tanaman berdasarkan Nama" << endl;
        cout << "10. Tampilkan Tanaman berdasarkan Kategori" << endl;
        cout << "11. Tampilkan Semua Kategori dan Tanaman" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        if (!(cin >> pilihan)) {
            break;
        }

        if (pilihan == 1) {
            infotypeKategori X;
            cout << "ID Kategori: ";
            cin >> X.idKategori;
            cout << "Nama Kategori: ";
            if (!(cin >> X.namaKategori)) {
                break;
            }
            if (findKategoriByID(L, X.idKategori) != nullptr) {
                cout << "Kategori dengan ID tersebut sudah ada." << endl;
            } else {
                addressKategori P = allocateKategori(X);
                insertLastKategori(L, P);
                cout << "Kategori berhasil ditambahkan." << endl;
            }

        } else if (pilihan == 2) {
            string idKategori;
            cout << "ID Kategori yang dihapus: ";
            cin >> idKategori;
            if (findKategoriByID(L, idKategori) == nullptr) {
                cout << "Kategori tidak ditemukan." << endl;
            } else {
                deleteKategoriBesertaTanaman(L, idKategori);
                cout << "Kategori dan seluruh tanamannya berhasil dihapus." << endl;
            }

        } else if (pilihan == 3 || pilihan == 4) {
            string kata;
            addressKategori P;

            if (pilihan == 3) {
                cout << "ID Kategori yang dicari: ";
                cin >> kata;
                P = findKategoriByID(L, kata);
            } else {
                cout << "Nama Kategori yang dicari: ";
                cin >> kata;
                P = findKategoriByNama(L, kata);
            }

            if (P != nullptr) {
                cout << "Ditemukan: " << P->info.idKategori << " - "
                     << P->info.namaKategori << endl;
            } else {
                cout << "Kategori tidak ditemukan." << endl;
            }
        } else if (pilihan == 5) {
            if (isEmpty(L)) {
                cout << "Belum ada kategori." << endl;
            } else {
                printKategori(L);
            }
        } else if (pilihan == 6) {
            string idKategori;
            infotypeTanaman X;
            cout << "ID Kategori tujuan: ";
            cin >> idKategori;
            if (findKategoriByID(L, idKategori) == nullptr) {
                cout << "Kategori tidak ditemukan." << endl;
            } else {
                cout << "ID Tanaman: ";
                cin >> X.idTanaman;
                if (findTanamanDiSemuaKategori(L, X.idTanaman) != nullptr) {
                    cout << "Tanaman dengan ID tersebut sudah ada." << endl;
                } else {
                    cout << "Nama Tanaman: ";
                    cin >> X.namaTanaman;
                    cout << "Nama Ilmiah: ";
                    cin >> X.namaIlmiah;
                    cout << "Kondisi Tanaman: ";
                    if (!(cin >> X.kondisiTanaman)) {
                        break;
                    }
                    insertTanamanKeKategori(L, idKategori, X);
                    cout << "Tanaman berhasil ditambahkan." << endl;
                }
            }
        } else if (pilihan == 7) {
            string idKategori;
            string idTanaman;
            cout << "ID Kategori: ";
            cin >> idKategori;
            cout << "ID Tanaman yang dihapus: ";
            cin >> idTanaman;
            addressKategori P = findKategoriByID(L, idKategori);
            if (P == nullptr) {
                cout << "Kategori tidak ditemukan." << endl;
            } else if (findTanamanByID(P->firstChild, idTanaman) == nullptr) {
                cout << "Tanaman tidak ditemukan pada kategori tersebut." << endl;
            } else {
                deleteTanamanDariKategori(L, idKategori, idTanaman);
                cout << "Tanaman berhasil dihapus." << endl;
            }
        } else if (pilihan == 8 || pilihan == 9) {
            string kata;
            if (pilihan == 8) {
                cout << "ID Tanaman yang dicari: ";
            } else {
                cout << "Nama Tanaman yang dicari: ";
            }
            cin >> kata;

            addressKategori P = L.first;
            addressTanaman Q = nullptr;
            while (P != nullptr) {
                if (pilihan == 8) {
                    Q = findTanamanByID(P->firstChild, kata);
                } else {
                    Q = findTanamanByNama(P->firstChild, kata);
                }
                if (Q != nullptr) {
                    break;
                }
                P = P->next;
            }

            if (Q != nullptr) {
                cout << "Ditemukan pada kategori: " << P->info.idKategori
                     << " - " << P->info.namaKategori << endl;
                cout << Q->info.idTanaman << " - " << Q->info.namaTanaman
                     << " - " << Q->info.namaIlmiah << " - "
                     << Q->info.kondisiTanaman << endl;
            } else {
                cout << "Tanaman tidak ditemukan." << endl;
            }
        } else if (pilihan == 10) {
            string idKategori;
            cout << "ID Kategori: ";
            cin >> idKategori;
            addressKategori P = findKategoriByID(L, idKategori);

            if (P == nullptr) {
                cout << "Kategori tidak ditemukan." << endl;
            } else if (P->firstChild == nullptr) {
                cout << "Kategori ini belum memiliki tanaman." << endl;
            } else {
                printTanaman(P->firstChild);
            }
        } else if (pilihan == 11) {
            if (isEmpty(L)) {
                cout << "Belum ada data." << endl;
            } else {
                printAll(L);
            }
        } else if (pilihan == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    while (!isEmpty(L)) {
        addressKategori P;
        deleteFirstKategori(L, P);
        deleteAllTanaman(P->firstChild);
        deallocateKategori(P);
    }

    return 0;
}
