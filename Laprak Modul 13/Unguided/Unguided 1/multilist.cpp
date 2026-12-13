#include "multilist.h"

boolean ListEmpty(listinduk L) {
    return (L.first == Nil);
}

boolean ListEmptyAnak(listanak L) {
    return (L.first == Nil);
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P) {
    address elm = new elemen_list_induk;
    if (elm != Nil) {
        elm->info = P;
        elm->next = Nil;
        elm->prev = Nil;
        CreateListAnak(elm->lanak);
    }
    return elm;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak elm = new elemen_list_anak;
    if (elm != Nil) {
        elm->info = P;
        elm->next = Nil;
        elm->prev = Nil;
    }
    return elm;
}

void dealokasi(address P) {
    if (P != Nil) {
        P->next = Nil;
        P->prev = Nil;
        delete P;
    }
}

void dealokasiAnak(address_anak P) {
    if (P != Nil) {
        P->next = Nil;
        P->prev = Nil;
        delete P;
    }
}

address findElm(listinduk L, infotypeinduk X) {
    address bantu = L.first;
    while (bantu != Nil) {
        if (bantu->info == X) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak bantu = Lanak.first;
    while (bantu != Nil) {
        if (bantu->info == X) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return Nil;
}

boolean fFindElm(listinduk L, address P) {
    address bantu = L.first;
    while (bantu != Nil) {
        if (bantu == P) {
            return true;
        }
        bantu = bantu->next;
    }
    return false;
}

boolean fFindElmanak(listanak Lanak, address_anak P) {
    address_anak bantu = Lanak.first;
    while (bantu != Nil) {
        if (bantu == P) {
            return true;
        }
        bantu = bantu->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (P == Nil || P == L.first) {
        return Nil;
    }
    return P->prev;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    (void)X;
    if (P == Nil || P == Lanak.first) {
        return Nil;
    }
    return P->prev;
}

void insertFirst(listinduk &L, address P) {
    if (P == Nil) return;
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil) return;
    if (Prec == L.last) {
        insertLast(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P) {
    if (P == Nil) return;
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (P == Nil || Prec == Nil) return;
    if (Prec == L.last) {
        insertLastAnak(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }
    P = L.first;
    address_anak ca = P->lanak.first;
    while (ca != Nil) {
        address_anak hapusAnak = ca;
        ca = ca->next;
        dealokasiAnak(hapusAnak);
    }
    P->lanak.first = Nil;
    P->lanak.last = Nil;

    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = L.first->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLast(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }
    P = L.last;
    address_anak ca = P->lanak.first;
    while (ca != Nil) {
        address_anak hapusAnak = ca;
        ca = ca->next;
        dealokasiAnak(hapusAnak);
    }
    P->lanak.first = Nil;
    P->lanak.last = Nil;

    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = L.last->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    if (ListEmpty(L) || Prec == Nil || Prec->next == Nil) {
        P = Nil;
        return;
    }
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }
    P->next = Nil;
    P->prev = Nil;

    address_anak ca = P->lanak.first;
    while (ca != Nil) {
        address_anak hapusAnak = ca;
        ca = ca->next;
        dealokasiAnak(hapusAnak);
    }
    P->lanak.first = Nil;
    P->lanak.last = Nil;
}

void delp(listinduk &L, infotypeinduk X) {
    address target = findElm(L, X);
    if (target == Nil) return;

    address_anak ca = target->lanak.first;
    while (ca != Nil) {
        address_anak hapusAnak = ca;
        ca = ca->next;
        dealokasiAnak(hapusAnak);
    }
    target->lanak.first = Nil;
    target->lanak.last = Nil;

    address dummy;
    if (target == L.first) {
        delFirst(L, dummy);
        dealokasi(dummy);
    } else if (target == L.last) {
        delLast(L, dummy);
        dealokasi(dummy);
    } else {
        delAfter(L, dummy, target->prev);
        dealokasi(dummy);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }
    P = L.first;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = L.first->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }
    P = L.last;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = L.last->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    if (ListEmptyAnak(L) || Prec == Nil || Prec->next == Nil) {
        P = Nil;
        return;
    }
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak target = findElm(L, X);
    if (target == Nil) return;

    address_anak dummy;
    if (target == L.first) {
        delFirstAnak(L, dummy);
        dealokasiAnak(dummy);
    } else if (target == L.last) {
        delLastAnak(L, dummy);
        dealokasiAnak(dummy);
    } else {
        delAfterAnak(L, dummy, target->prev);
        dealokasiAnak(dummy);
    }
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "List induk kosong" << endl;
        return;
    }
    address bantu = L.first;
    while (bantu != Nil) {
        cout << "Induk: " << bantu->info << " -> ";
        printInfoAnak(bantu->lanak);
        bantu = bantu->next;
    }
}

int nbList(listinduk L) {
    int count = 0;
    address bantu = L.first;
    while (bantu != Nil) {
        count++;
        bantu = bantu->next;
    }
    return count;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "(tidak ada anak)" << endl;
        return;
    }
    address_anak bantu = Lanak.first;
    cout << "[ ";
    while (bantu != Nil) {
        cout << bantu->info;
        if (bantu->next != Nil) cout << " <-> ";
        bantu = bantu->next;
    }
    cout << " ]" << endl;
}

int nbListAnak(listanak Lanak) {
    int count = 0;
    address_anak bantu = Lanak.first;
    while (bantu != Nil) {
        count++;
        bantu = bantu->next;
    }
    return count;
}

void delAll(listinduk &L) {
    address bantu = L.first;
    while (bantu != Nil) {
        address hapusInduk = bantu;
        bantu = bantu->next;

        address_anak ca = hapusInduk->lanak.first;
        while (ca != Nil) {
            address_anak hapusAnak = ca;
            ca = ca->next;
            dealokasiAnak(hapusAnak);
        }
        hapusInduk->lanak.first = Nil;
        hapusInduk->lanak.last = Nil;
        dealokasi(hapusInduk);
    }
    L.first = Nil;
    L.last = Nil;
}