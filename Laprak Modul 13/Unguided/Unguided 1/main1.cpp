#include "multilist.h"
#include <iostream>

using namespace std;

int main() {
    listinduk L;
    CreateList(L);

    // Menambahkan elemen induk
    address P1 = alokasi(1);
    address P2 = alokasi(2);
    address P3 = alokasi(3);

    insertFirst(L, P1);
    insertLast(L, P3);
    insertAfter(L, P2, P1);

    // Menambahkan elemen anak pada induk
    insertFirstAnak(P1->lanak, alokasiAnak(10));
    insertLastAnak(P1->lanak, alokasiAnak(20));
    insertLastAnak(P2->lanak, alokasiAnak(30));

    cout << "Jumlah induk: " << nbList(L) << endl;
    cout << "Jumlah anak induk 1: " << nbListAnak(P1->lanak) << endl;
    printInfo(L);

    // Menghapus elemen anak
    delPAnak(P1->lanak, 10);
    cout << "Setelah hapus anak 10:" << endl;
    printInfo(L);

    // Menghapus elemen induk beserta anaknya
    delp(L, 2);
    cout << "Setelah hapus induk 2:" << endl;
    printInfo(L);

    // Menghapus seluruh list
    delAll(L);
    cout << "Setelah delAll, jumlah induk: " << nbList(L) << endl;

    return 0;
}