#include "circularlist.h"

void createList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    if (P != Nil) {
        P->info = x;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address &P) {
    if (P != Nil) {
        P->next = Nil;
        delete P;
        P = Nil;
    }
}

void insertFirst(List &L, address P) {
    if (P == Nil) return;
    if (L.First == Nil) {
        L.First = P;
        P->next = L.First;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        P->next = L.First;
        last->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (Prec == Nil || P == Nil || L.First == Nil) return;
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P) {
    if (P == Nil) return;
    if (L.First == Nil) {
        L.First = P;
        P->next = L.First;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        last->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
        return;
    }
    P = L.First;
    if (P->next == L.First) {
        P->next = Nil;
        L.First = Nil;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        L.First = L.First->next;
        last->next = L.First;
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    if (L.First == Nil || Prec == Nil) {
        P = Nil;
        return;
    }
    if (Prec->next == L.First) {
        deleteFirst(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
        return;
    }
    if (L.First->next == L.First) {
        P = L.First;
        P->next = Nil;
        L.First = Nil;
    } else {
        address prev = L.First;
        while (prev->next->next != L.First) {
            prev = prev->next;
        }
        P = prev->next;
        prev->next = L.First;
        P->next = Nil;
    }
}

address findElm(List L, infotype x) {
    if (L.First == Nil) return Nil;
    address bantu = L.First;
    do {
        if (bantu->info.nim == x.nim) {
            return bantu;
        }
        bantu = bantu->next;
    } while (bantu != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) return;
    address bantu = L.First;
    do {
        cout << "Nana: " << bantu->info.nama << endl;
        cout << "NIM : " << bantu->info.nim << endl;
        cout << "L/P : " << bantu->info.jenis_kelamin << endl;
        cout << "IPK : " << bantu->info.ipk << endl << endl;
        bantu = bantu->next;
    } while (bantu != L.First);
}