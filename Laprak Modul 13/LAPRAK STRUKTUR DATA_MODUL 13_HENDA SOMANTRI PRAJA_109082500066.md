# <h1 align="center">LAPORAN PRAKTIKUM MODUL 13 - MULTI LINKED LIST</h1>
<h3 align="center">HENDA SOMANTRI PRAJA - 109082500066</h3>

## Dasar Teori
Multi linked list merupakan bentuk pengembangan dari linked list ketika satu simpul dapat menyimpan lebih dari satu pointer penghubung [1]. Dengan tambahan pointer ini, simpul tidak hanya terhubung ke simpul berikutnya dalam satu deret, tetapi juga bisa mengarah ke list lain atau simpul lain sesuai kebutuhan data [1].

### A. Konsep Dasar dan Struktur Multi Linked List<br/>
#### 1. Pengertian dan Karakteristik Multi Linked List
Multi linked list menyusun simpul-simpul secara dinamis dengan beberapa pointer sehingga relasi antardata dapat diatur lebih fleksibel [1]. Struktur ini cocok dipakai ketika data memiliki keterkaitan lebih dari satu jalur atau kelompok tanpa harus dipaksakan masuk ke satu list tunggal [1].
#### 2. Perbedaan Struktur List Induk–List Anak dan Multi-Pointer
Pada praktikum, multi linked list sering diwujudkan lewat hubungan list induk dan list anak, di mana simpul pada list induk membawa pointer untuk menuju ke list anak masing-masing sambil tetap terhubung antarsimpul induk [1]. Selain itu, konsep multi linked list juga mencakup simpul berpointer jamak yang terhubung ke beberapa simpul atau posisi lain, sehingga pengaturan pointer perlu disesuaikan dengan bentuk list yang dipakai [1].

### B. Operasi Dasar pada Multi Linked List<br/>
#### 1. Operasi Pencarian Data (Searching)
Pencarian dilakukan dengan menyusuri list utama terlebih dahulu lalu mengikuti pointer atau list anak yang terkait untuk menemukan data yang dicari [1]. Pada pola list induk dan list anak, penelusuran biasanya mencari simpul induk yang sesuai dulu sebelum memeriksa isi list anaknya, sedangkan pada relasi multi-pointer penelusuran mengikuti jalur pointer yang tersedia [1].
#### 2. Operasi Penambahan Data (Insertion)
Penambahan data dilakukan dengan menyisipkan simpul baru ke list induk, list anak, atau posisi lain yang terhubung sambil memperbarui pointer-pointer terkait [1]. Jika menyisipkan elemen ke list anak, perubahan pointer cukup dilakukan pada list anak milik induk tersebut agar sambungan list induk dan list anak lain tetap aman [1].
#### 3. Operasi Penghapusan dan Penelusuran Data (Deletion dan Traversal)
Penghapusan data harus mengatur ulang pointer di sekitar simpul yang dihapus agar rantai list tidak terputus dan tidak menyisakan pointer menggantung atau memori yang bocor [1]. Untuk traversal, proses berjalan dengan menyusuri simpul-simpul pada list beserta list anak atau tautan yang terhubung dengannya guna menampilkan maupun memproses seluruh isi data [1].

## Guided (Contoh Soal)

### 1. Guided 1

### 1.1 mll.h

```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

### 1.2 mll.cpp

```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

### 1.3 main.cpp

```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```

### Penjelasan
File mll.h digunakan sebagai berkas header yang mendefinisikan struktur data (KategoriMakanan, DataMakanan, nodeParent, nodeChild, listInduk, dan listAnak) beserta tipe pointer dan deklarasi seluruh fungsi maupun prosedur pengelolaan multi linked list pada kasus menu restoran. Hasilnya adalah tersedianya rancangan struktur data dua arah dan daftar antarmuka operasi, mulai dari inisialisasi, alokasi serta dealokasi, penyisipan, penghapusan, pencarian, pembaruan data, pencetakan, hingga penghapusan list—yang terpusat dan terlindungi dari duplikasi deklarasi melalui #ifndef MLL_H untuk dipakai oleh berkas implementasi dan program utama.

File mll.cpp digunakan untuk mengimplementasikan seluruh fungsi dan prosedur dari mll.h guna mengatur hubungan pointer next dan prev pada list induk maupun list anak secara dinamis, termasuk kondisi khusus list kosong atau satu elemen serta pembersihan list anak saat simpul induk dihapus. Hasilnya adalah perubahan struktur data di memori yang disertai pesan status di konsol untuk setiap proses penambahan, penghapusan, pencarian ID, pembaruan data, maupun pencetakan isi list induk, list anak, atau keseluruhan struktur multi linked list.

File main.cpp digunakan sebagai program utama untuk menjalankan simulasi dan pengujian pengelolaan kategori serta menu makanan restoran dengan memanggil fungsi-fungsi dari mll.h dan mll.cpp. Hasilnya adalah tampilan keluaran konsol bertahap yang memperlihatkan proses pembuatan kategori dan item menu, hasil pencarian ID yang berhasil maupun tidak ditemukan, perubahan data setelah proses update, serta kondisi akhir daftar menu setelah dilakukan penghapusan simpul anak dan simpul induk terakhir.


## Unguided (Soal Latihan)

### 1. Unguided 2
Perhatikan program 46 multilist.h, buat multilist.cpp untuk implementasi semua fungsi pada multilist.h. Buat main.cpp untuk pemanggilan fungsi-fungsi tersebut.

### multilist.h

```C++
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#define Nil NULL

using namespace std;

typedef bool boolean;
typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

// Struktur elemen list anak (doubly linked list)
struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

// Struktur list anak
struct listanak {
    address_anak first;
    address_anak last;
};

// Struktur elemen list induk (doubly linked list yang membawahi list anak)
struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

// Struktur list induk
struct listinduk {
    address first;
    address last;
};

// Pengecekan list kosong
boolean ListEmpty(listinduk L);
boolean ListEmptyAnak(listanak L);

// Pembuatan list kosong
void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

// Manajemen memori
address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

// Pencarian elemen
address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
boolean fFindElm(listinduk L, address P);
boolean fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

// Penambahan elemen
void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

// Penghapusan elemen
void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delp(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

// Proses menampilkan dan menghitung elemen
void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

// Proses menghapus seluruh list
void delAll(listinduk &L);

#endif
```

### multilist.cpp

```C++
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
```

### main1.cpp

```C++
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
```

### Output Unguided 2 :
![Output Unguided 2](https://github.com/Henda-SP/Henda-Somantri-Praja-109082500066-Laporan-Praktikum-Struktur-Data/blob/main/Laprak%20Modul%2013/Output%20Unguided%202.png)

### Penjelasan Unguided 2 
File multilist.h digunakan sebagai berkas header yang mendefinisikan struktur data (elemen_list_anak, listanak, elemen_list_induk, dan listinduk) beserta alias tipe data (boolean, infotypeanak, infotypeinduk, address, dan address_anak) serta deklarasi seluruh fungsi dan prosedur multi linked list bertipe integer. Hasilnya adalah tersedianya spesifikasi antarmuka operasi doubly linked list dua tingkat, mencakup pengecekan list kosong, pembuatan list, alokasi serta dealokasi, pencarian elemen dan elemen sebelumnya, penyisipan dan penghapusan pada induk maupun anak, pencetakan serta penghitungan jumlah elemen, hingga penghapusan seluruh list yang terlindungi dari include ganda lewat #ifndef MULTILIST_H_INCLUDED.

File multilist.cpp digunakan untuk mengimplementasikan seluruh fungsi dan prosedur dari multilist.h guna mengatur relasi pointer next dan prev pada listinduk maupun listanak, termasuk pembersihan elemen anak saat elemen induk dihapus atau saat delAll dipanggil. Hasilnya adalah manipulasi struktur multi linked list secara dinamis di memori serta pengembalian nilai status, alamat simpul, atau jumlah elemen sesuai operasi pengecekan, pencarian, penyisipan, penghapusan, penghitungan, maupun pencetakan yang dijalankan.

File main1.cpp digunakan sebagai program utama untuk menjalankan dan menguji operasi-operasi dasar pada multilist.h dan multilist.cpp menggunakan data induk bernilai 1, 2, 3 serta data anak bernilai 10, 20, dan 30. Hasilnya adalah keluaran yang menunjukkan jumlah induk dan anak, susunan isi induk beserta daftar anaknya sebelum dan sesudah penghapusan anak 10 serta induk 2, hingga kondisi akhir list yang kosong setelah delAll dijalankan.


### 2. Unguided 3
Buatlah ADT Multi Linked lis sebagai berikut di dalam file "circularlist.h"
Type infotype : mahasiswa <
    Nama : string      
    Nim : string   
    Jenis_kelamin : char   
    ipk : float >   
Type address : pointer to ElmList   
Type ElmList <
    info : infotype   
    next : address >   
Type List <
    First : address >
   
Terdapat 11 fungsi/prosedur untuk ADT circularlist
- procedure CreateList(input/output L : List)
- function alokasi (x: infotype) -> address
- procedure dealokasi (input/output P: address)
- procedure insertFirst(input/output L: List, input P: address)
- procedure insertAfter(input/output L: List, input Prec: address, P: address)
- procedure insertLast(input/output L: List, input P: address)
- procedure deleteFirst(input/output L: List, input/output P: address)
- procedure deleteAfter(input/output L: List, input Prec: address, input/output P: address)
- procedure deleteLast(input/output L: List, P: address)
- function findElm(L: List, x: infotype) -> address
- procedure printInfo(input L: List)

Keterangan:
- fungsi findElm mencari elemen di dalam list L berdasarkan nim
    - fungsi mengembalikan elemen dengan info nim == x.nim jika ditemukan
    - fungsi mengembalikan NIL jika tidak ditemukan

Buat Implementasi ADT Doubly Linked list pada file "circularlist.cpp". Tambahkan fungsi/prosedur berikut pada file "main.cpp"
- fungsi create (in nama, nim: string, jenis_kelamin: char, ipk: float)
    - fungsi disediakan, ketik ulang code yang diberikan
    - fungsi mengalokasikan sebuah elemen list dengan info sesuai input

Cobalah hasil implementasi ADT pada file "main.cpp"

### circularlist.h

```C++
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
#define Nil NULL

using namespace std;

// Tipe data informasi mahasiswa
struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

// Struktur elemen circular list
struct ElmList {
    infotype info;
    address next;
};

// Struktur circular list
struct List {
    address First;
};

// Prototipe 11 fungsi/prosedur ADT circularlist
void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#endif
```

### circularlist.cpp

```C++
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
```

### main2.cpp

```C++
#include "circularlist.h"
#include <iostream>

using namespace std;

// Mengalokasikan elemen list dengan info sesuai input
address createData(string nama, string nim, char jenis_kelamin, float ipk) {
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main() {
    List L, A, B, L2;
    (void)A;
    (void)B;
    (void)L2;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout << "coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);
    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);
    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);
    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);
    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'l', 3.4);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);

    printInfo(L);

    return 0;
}
```

### Output Unguided 3 :
![Output Unguided 3](https://github.com/Henda-SP/Henda-Somantri-Praja-109082500066-Laporan-Praktikum-Struktur-Data/blob/main/Laprak%20Modul%2013/Output%20Unguided%203.png)

### Penjelasan Unguided 3
File circularlist.h digunakan sebagai berkas header yang mendefinisikan struktur data mahasiswa (nama, nim, jenis_kelamin, ipk), ElmList, dan List beserta alias infotype dan address, sekaligus mendeklarasikan 11 fungsi serta prosedur untuk circular linked list. Hasilnya adalah tersedianya rancangan tipe data dan kontrak antarmuka operasi list melingkar, mulai dari pembuatan list, alokasi dan dealokasi, penyisipan di awal, setelah simpul tertentu, dan akhir, penghapusan di awal, setelah simpul tertentu, dan akhir, pencarian berdasarkan NIM, hingga pencetakan data—yang terlindungi dari include ganda lewat #ifndef CIRCULARLIST_H_INCLUDED.

File circularlist.cpp digunakan untuk mengimplementasikan ke-11 fungsi dan prosedur dari circularlist.h dengan menjaga sifat melingkar pada pointer next sehingga simpul terakhir selalu mengarah kembali ke L.First (dan sebaliknya saat disisipkan atau dihapus). Hasilnya adalah perubahan struktur circular linked list secara dinamis di memori, pengembalian alamat simpul hasil pencarian findElm berdasarkan kecocokan nim, serta pencetakan informasi seluruh simpul mahasiswa menggunakan perulangan do-while hingga kembali ke simpul awal.

File main2.cpp digunakan sebagai program utama untuk menguji ADT circular linked list dengan fungsi pembantu createData yang mengalokasikan elemen mahasiswa baru lalu menyisipkannya ke dalam list menggunakan insertFirst, insertLast, findElm, dan insertAfter. Hasilnya adalah pembentukan urutan data mahasiswa secara melingkar beserta penyisipan data tambahan (Cindi, Hilmi, dan Eli) di posisi setelah NIM tertentu, lalu pencetakan daftar lengkap mahasiswa ke konsol melalui printInfo.


## Kesimpulan
Pengembangan struktur data multi linked list memberi keleluasaan dalam mengelola relasi data dinamis melalui simpul berpointer jamak, baik pada pola list induk dan list anak maupun hubungan multi-pointer sebagaimana dikaji oleh Patel & Mahariba (2019). Pada program Guided (mll.h, mll.cpp, main.cpp) dan latihan Unguided 2 (multilist.h, multilist.cpp, main1.cpp), pola induk–anak diwujudkan memakai doubly linked list agar operasi penyisipan, pencarian, pembaruan, penghapusan, penelusuran, dan pelepasan memori berjalan terstruktur tanpa meninggalkan elemen anak yang tidak terkelola.

Di sisi lain, latihan Unguided 3 (circularlist.h, circularlist.cpp, main2.cpp) menerapkan circular linked list pada data mahasiswa dengan menghubungkan simpul terakhir kembali ke L.First melalui pointer next, sehingga seluruh proses alokasi, penyisipan, penghapusan, pencarian NIM, hingga pencetakan dapat berlangsung dalam satu siklus list. Pemisahan antara berkas header, implementasi fungsi, dan program pengujian pada seluruh latihan tersebut menegaskan pentingnya ketelitian pembaruan pointer dan dealokasi memori agar integritas data tetap terjaga selama program dijalankan.


## Referensi
<br> [1] Patel, S. H., & Mahariba, A. J. (2019). Word Search Puzzle using Multi-Linked Lists. International Journal of Engineering and Advanced Technology (IJEAT), 8(4S2). https://www.researchgate.net/publication/372736798_Word_Search_Puzzle_using_Multi-Linked_Lists