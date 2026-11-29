#include <iostream>
#include "header.h"

using namespace std;

void createList(list &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmpty(list L) {
    return L.first == nullptr;
}

int countKategori(list L) {
    int jumlah = 0;
    addressKategori P = L.first;
    while (P != nullptr) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

addressKategori allocateKategori(infotypeKategori X) {
    addressKategori P = new elmlistKategori;
    P->info = X;
    P->next = nullptr;
    P->prev = nullptr;
    P->firstChild = nullptr;
    return P;
}

void deallocateKategori(addressKategori &P) {
    if (P != nullptr) {
        delete P;
        P = nullptr;
    }
}

void insertFirstKategori(list &L, addressKategori P) {
    if (P == nullptr) {
        return;
    }

    P->prev = nullptr;
    P->next = L.first;
    if (isEmpty(L)) {
        L.last = P;
    } else {
        L.first->prev = P;
    }
    L.first = P;
}

void insertLastKategori(list &L, addressKategori P) {
    if (P == nullptr) {
        return;
    }

    if (isEmpty(L)) {
        insertFirstKategori(L, P);
    } else {
        P->next = nullptr;
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertAfterKategori(list &L, addressKategori Prec, addressKategori P) {
    if (Prec == nullptr || P == nullptr) {
        return;
    }

    if (Prec == L.last) {
        insertLastKategori(L, P);
    } else {
        P->prev = Prec;
        P->next = Prec->next;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void deleteFirstKategori(list &L, addressKategori &P) {
    P = L.first;
    if (P == nullptr) {
        return;
    }

    L.first = P->next;
    if (L.first == nullptr) {
        L.last = nullptr;
    } else {
        L.first->prev = nullptr;
    }
    P->next = nullptr;
}

void deleteLastKategori(list &L, addressKategori &P) {
    if (L.first == L.last) {
        deleteFirstKategori(L, P);
    } else {
        P = L.last;
        L.last = P->prev;
        L.last->next = nullptr;
        P->prev = nullptr;
    }
}

void deleteAfterKategori(list &L, addressKategori Prec, addressKategori &P) {
    P = nullptr;
    if (Prec == nullptr || Prec->next == nullptr) {
        return;
    }

    if (Prec->next == L.last) {
        deleteLastKategori(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = nullptr;
        P->prev = nullptr;
    }
}

addressKategori findKategoriByID(list L, string idKategori) {
    addressKategori P = L.first;
    while (P != nullptr && P->info.idKategori != idKategori) {
        P = P->next;
    }
    return P;
}

addressKategori findKategoriByNama(list L, string namaKategori) {
    addressKategori P = L.first;
    while (P != nullptr && P->info.namaKategori != namaKategori) {
        P = P->next;
    }
    return P;
}

void printKategori(list L) {
    addressKategori P = L.first;
    while (P != nullptr) {
        cout << P->info.idKategori << " - " << P->info.namaKategori << endl;
        P = P->next;
    }
}

addressTanaman allocateTanaman(infotypeTanaman X) {
    addressTanaman P = new elmlistTanaman;
    P->info = X;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void deallocateTanaman(addressTanaman &P) {
    if (P != nullptr) {
        delete P;
        P = nullptr;
    }
}

void insertFirstTanaman(addressTanaman &firstChild, addressTanaman P) {
    if (P == nullptr) {
        return;
    }

    P->prev = nullptr;
    P->next = firstChild;
    if (firstChild != nullptr) {
        firstChild->prev = P;
    }
    firstChild = P;
}

void insertLastTanaman(addressTanaman &firstChild, addressTanaman P) {
    if (P == nullptr) {
        return;
    }

    if (firstChild == nullptr) {
        insertFirstTanaman(firstChild, P);
    } else {
        addressTanaman Q = firstChild;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
        P->prev = Q;
        P->next = nullptr;
    }
}

void insertAfterTanaman(addressTanaman &, addressTanaman Prec, addressTanaman P) {
    if (Prec == nullptr || P == nullptr) {
        return;
    }

    P->next = Prec->next;
    P->prev = Prec;
    if (P->next != nullptr) {
        P->next->prev = P;
    }
    Prec->next = P;
}

void deleteFirstTanaman(addressTanaman &firstChild, addressTanaman &P) {
    P = firstChild;
    if (P == nullptr) {
        return;
    }

    firstChild = P->next;
    if (firstChild != nullptr) {
        firstChild->prev = nullptr;
    }
    P->next = nullptr;
}

void deleteLastTanaman(addressTanaman &firstChild, addressTanaman &P) {
    if (firstChild == nullptr || firstChild->next == nullptr) {
        deleteFirstTanaman(firstChild, P);
    } else {
        P = firstChild;
        while (P->next != nullptr) {
            P = P->next;
        }
        P->prev->next = nullptr;
        P->prev = nullptr;
    }
}

void deleteAfterTanaman(addressTanaman &, addressTanaman Prec, addressTanaman &P) {
    P = nullptr;
    if (Prec == nullptr || Prec->next == nullptr) {
        return;
    }

    P = Prec->next;
    Prec->next = P->next;
    if (Prec->next != nullptr) {
        Prec->next->prev = Prec;
    }
    P->next = nullptr;
    P->prev = nullptr;
}

addressTanaman findTanamanByID(addressTanaman firstChild, string idTanaman) {
    addressTanaman P = firstChild;
    while (P != nullptr && P->info.idTanaman != idTanaman) {
        P = P->next;
    }
    return P;
}

addressTanaman findTanamanByNama(addressTanaman firstChild, string namaTanaman) {
    addressTanaman P = firstChild;
    while (P != nullptr && P->info.namaTanaman != namaTanaman) {
        P = P->next;
    }
    return P;
}

void printTanaman(addressTanaman firstChild) {
    addressTanaman P = firstChild;
    while (P != nullptr) {
        cout << P->info.idTanaman << " - " << P->info.namaTanaman << " - " << P->info.namaIlmiah << " - " << P->info.kondisiTanaman << endl;
        P = P->next;
    }
}

void deleteAllTanaman(addressTanaman &firstChild) {
    addressTanaman P;
    while (firstChild != nullptr) {
        deleteFirstTanaman(firstChild, P);
        deallocateTanaman(P);
    }
}

void insertTanamanKeKategori(list &L, string idKategori, infotypeTanaman X) {
    addressKategori K = findKategoriByID(L, idKategori);
    if (K != nullptr) {
        addressTanaman P = allocateTanaman(X);
        insertLastTanaman(K->firstChild, P);
    }
}

void deleteTanamanDariKategori(list &L, string idKategori, string idTanaman) {
    addressKategori K = findKategoriByID(L, idKategori);
    if (K == nullptr) {
        return;
    }

    addressTanaman P = findTanamanByID(K->firstChild, idTanaman);
    if (P == nullptr) {
        return;
    }

    if (P == K->firstChild) {
        deleteFirstTanaman(K->firstChild, P);
    } else {
        addressTanaman Prec = P->prev;
        deleteAfterTanaman(K->firstChild, Prec, P);
    }
    deallocateTanaman(P);
}

void deleteKategoriBesertaTanaman(list &L, string idKategori) {
    addressKategori P = findKategoriByID(L, idKategori);
    if (P == nullptr) {
        return;
    }

    if (P == L.first) {
        deleteFirstKategori(L, P);
    } else if (P == L.last) {
        deleteLastKategori(L, P);
    } else {
        addressKategori Prec = P->prev;
        deleteAfterKategori(L, Prec, P);
    }
    deleteAllTanaman(P->firstChild);
    deallocateKategori(P);
}

addressTanaman findTanamanDiSemuaKategori(list L, string idTanaman) {
    addressKategori P = L.first;
    addressTanaman Q = nullptr;
    while (P != nullptr && Q == nullptr) {
        Q = findTanamanByID(P->firstChild, idTanaman);
        P = P->next;
    }
    return Q;
}

void printTanamanByKategori(list L, string idKategori) {
    addressKategori K = findKategoriByID(L, idKategori);
    if (K != nullptr) {
        printTanaman(K->firstChild);
    }
}

void printAll(list L) {
    addressKategori P = L.first;
    while (P != nullptr) {
        cout << P->info.idKategori << " - " << P->info.namaKategori << endl;
        if (P->firstChild == nullptr) {
            cout << "Kategori ini belum memiliki tanaman." << endl;
        } else {
            printTanaman(P->firstChild);
        }
        P = P->next;
    }
}
