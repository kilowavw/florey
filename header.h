#ifndef HEADER_H
#define HEADER_H

#include <string>
using namespace std;

struct infotypeKategori {
    string idKategori;
    string namaKategori;
};

struct infotypeTanaman {
    string idTanaman;
    string namaTanaman;
    string namaIlmiah;
    string kondisiTanaman;
};

typedef struct elmlistKategori *addressKategori;
typedef struct elmlistTanaman *addressTanaman;

struct elmlistKategori {
    infotypeKategori info;
    addressKategori next;
    addressKategori prev;
    addressTanaman firstChild;
};

struct elmlistTanaman {
    infotypeTanaman info;
    addressTanaman next;
    addressTanaman prev;
};

struct list {
    addressKategori first;
    addressKategori last;
};

void createList(list &L);
bool isEmpty(list L);
int countKategori(list L);

addressKategori allocateKategori(infotypeKategori X);
void deallocateKategori(addressKategori &P);
void insertFirstKategori(list &L, addressKategori P);
void insertLastKategori(list &L, addressKategori P);
void insertAfterKategori(list &L, addressKategori Prec, addressKategori P);
void deleteFirstKategori(list &L, addressKategori &P);
void deleteLastKategori(list &L, addressKategori &P);
void deleteAfterKategori(list &L, addressKategori Prec, addressKategori &P);
addressKategori findKategoriByID(list L, string idKategori);
addressKategori findKategoriByNama(list L, string namaKategori);
void printKategori(list L);

addressTanaman allocateTanaman(infotypeTanaman X);
void deallocateTanaman(addressTanaman &P);
void insertFirstTanaman(addressTanaman &firstChild, addressTanaman P);
void insertLastTanaman(addressTanaman &firstChild, addressTanaman P);
void insertAfterTanaman(addressTanaman &firstChild, addressTanaman Prec, addressTanaman P);
void deleteFirstTanaman(addressTanaman &firstChild, addressTanaman &P);
void deleteLastTanaman(addressTanaman &firstChild, addressTanaman &P);
void deleteAfterTanaman(addressTanaman &firstChild, addressTanaman Prec, addressTanaman &P);
addressTanaman findTanamanByID(addressTanaman firstChild, string idTanaman);
addressTanaman findTanamanByNama(addressTanaman firstChild, string namaTanaman);
void printTanaman(addressTanaman firstChild);
void deleteAllTanaman(addressTanaman &firstChild);

void insertTanamanKeKategori(list &L, string idKategori, infotypeTanaman X);
void deleteTanamanDariKategori(list &L, string idKategori, string idTanaman);
void deleteKategoriBesertaTanaman(list &L, string idKategori);
addressTanaman findTanamanDiSemuaKategori(list L, string idTanaman);
void printTanamanByKategori(list L, string idKategori);
void printAll(list L);

#endif