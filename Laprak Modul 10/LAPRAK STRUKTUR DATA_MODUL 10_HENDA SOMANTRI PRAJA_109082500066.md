# <h1 align="center">LAPORAN PRAKTIKUM MODUL 10 - TREE (BAGIAN PERTAMA)</h1>
<h3 align="center">HENDA SOMANTRI PRAJA - 109082500066</h3>

## Dasar Teori
Tree merupakan struktur data non-linier hierarkis yang tersusun atas simpul (node) yang dihubungkan oleh sisi (edge) dengan satu simpul utama sebagai akar (root) dan percabangan bertingkat ke simpul-simpul di bawahnya [2]. Berbeda dengan struktur linier seperti array atau linked list, struktur tree merepresentasikan hubungan bertingkat serta pemrosesan data yang lebih terstruktur dan efisien, termasuk melalui variasi pohon biner (binary tree) dan binary search tree (BST) [1,2].

### A. Konsep Dasar Tree dan Binary Search Tree (BST) <br/>

#### 1. Pengertian dan Karakteristik Tree  
Tree adalah struktur data hierarkis yang terdiri dari simpul-simpul yang terhubung, dimulai dari simpul root hingga simpul-simpul daun (leaf) di bagian terbawah [2]. Struktur ini mempermudah pengelolaan data bertingkat serta memberikan efisiensi pemrosesan data yang lebih baik dibandingkan struktur data linier pada pengolahan data komputer [1,2].
#### 2. Konsep Binary Tree dan Aturan Binary Search Tree (BST)
Binary tree adalah jenis pohon di mana setiap simpul memiliki paling banyak dua anak (child), yaitu anak kiri (left child) dan anak kanan (right child) [1]. Pada binary search tree (BST), penempatan nilai diatur dengan aturan bahwa nilai pada subpohon kiri lebih kecil daripada simpul induknya (parent) dan nilai pada subpohon kanan lebih besar daripada simpul induknya, sehingga mendukung pencarian dan pemrosesan data yang lebih cepat. [1,2].

### B. Operasi Dasar pada Binary Search Tree (BST) <br/>

#### 1. Operasi Pencarian Data (Searching)
Operasi pencarian pada BST digunakan untuk menemukan simpul dengan nilai tertentu dengan membandingkan nilai target terhadap simpul saat ini, lalu bergerak ke cabang kiri jika nilai lebih kecil atau ke cabang kanan jika nilai lebih besar [1,2]. Mekanisme percabangan ini membuat proses pencarian data lebih efisien dibandingkan pencarian linier satu per satu [1,2].
#### 2. Operasi Penambahan Data (Insertion)
Operasi penambahan data menyisipkan simpul baru ke posisi yang sesuai dengan aturan BST, yakni menelusuri pohon dari simpul root hingga menemukan slot kosong di cabang kiri atau kanan yang tepat [1,2]. Aturan penempatan yang konsisten memastikan simpul tetatp terurut secara BST setelah proses penyisipan selesai [1,2].
#### 3. Operasi Penghapusan dan Penelusuran Data (Deletion dan Traversal)
Operasi penghapusan data ditujukan untuk menghapus simpul tertentu dari struktur BST sambil memperhatikan hubungan antar cabang dan sifat urutan pohon agar tetap valid [1,2]. Selain itu, penelusuran (traversal) dilakukan untuk mengunjungi simpul-simpul pada pohon sesuai urutan tertentu untuk menampilkan atau memproses data secara sistematis [1,2].

## Guided (Contoh Soal)

### 1. Guided 1

### 1.1 rekursif.h

```C++
#ifndef REKURSIF_H
#define REKURSIF_H

// Deklarasi fungsi rekursif pangkat 2.
int pangkat_2(int x);

#endif
```

### 1.2 rekursif.cpp

```C++
#include "rekursif.h"

// Implementasi fungsi rekursif pangkat 2.
int pangkat_2(int x) {
    // Kondisi khusus (base case).
    if (x == 0) {
        return 1;
    }
    // Pemanggilan fungsi itu sendiri (recursive case).
    else {
        return 2 * pangkat_2(x - 1);
    }
}
```

### 1.3 main.cpp

```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }

    return 0;
}
```

### Penjelasan
File rekursif.h berfungsi sebagai antarmuka deklarasi fungsi rekursif dengan include guard (#ifndef REKURSIF_H, #define REKURSIF_H, #endif) supaya isi header tidak dimuat ganda saat disertakan ke beberapa berkas kompilasi. Di dalamnya hanya dideklarasikan satu fungsi bernama pangkat_2(int x) yang menerima parameter bilangan bulat x dan mengembalikan hasil perpangkatan dua dalam tipe int.

File rekursif.cpp mengimplementasikan rekursif.h dan mendefinisikan logika perhitungan pangkat_2(int x) secara rekursif. Saat nilai x sama dengan 0, fungsi langsung mengembalikan 1 sebagai base case untuk menghentikan perulangan pemanggilan fungsi. Untuk nilai x selain nol, akan mengembalikan hasil 2 * pangkat_2(x - 1), sehingga nilai pangkat dibangun dari hasil pemanggilan yang terus dikurangi satu hingga mencapai kondisi berhenti.

File main.cpp ini digunakan untuk menjalankan program. Program meminta pengguna memasukkan bilangan bulat x, lalu memeriksa apakah x bernilai negatif, jika kurang dari 0, program menampilkan pesan validasi bahwa input harus lebih besar atau sama dengan 0. Apabila input valid, program memanggil pangkat_2(x) dan mencetak hasil perhitungan 2^x ke layar sebelum mengakhiri eksekusi dengan nilai kembali 0.


### 2. Guided 2

### 2.1 bst.h

```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

### 2.2 bst.cpp

```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
}
```

### 2.3 main.cpp

```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```

### Penjelasan
File bst.h mendefinisikan Nil sebagai NULL, alias pointer node yang menunjuk ke struct BST, serta alias BinTree yang juga merujuk ke tipe node. Setiap struct BST menyimpan sebuah nilai angka bertipe int bersama dua pointer anak, yaitu left dan right. Selain struktur data, header ini mendeklarasikan seluruh prototipe fungsi dan prosedur pengelolaan pohon—mulai dari pengecekan kosong (isEmpty), inisialisasi (createTree), alokasi dan dealokasi memori (alokasi, dealokasi), penyisipan (insertNode), pencarian (searchByData), tiga metode penelusuran (preOrder, inOrder, postOrder), penghapusan (deleteNode, deleteTree), pencarian ujung cabang (mostRight, mostLeft), hingga perhitungan ukuran dan tinggi (size, height).

File bst.h mengimplementasikan seluruh operasi dasar maupun lanjutan pada BinTree menggunakan referensi pointer (BinTree &tree) pada fungsi yang mengubah struktur pohon. createTree menginisialisasi pohon menjadi Nil, isEmpty memeriksa apakah pohon kosong, sementara alokasi dan dealokasi mengelola pembuatan serta pelepasan node di memori menggunakan new dan delete. Penyisipan pada insertNode menempatkan nilai lebih kecil ke left dan nilai lebih besar ke right secara rekursif, sedangkan searchByData menelusuri node secara iteratif sambil mencatat parent, sibling, serta anak kiri dan kanan dari data yang ditemukan.

Penelusuran urutan node diatur secara rekursif melalui preOrder (simpul saat ini, kiri, kanan), inOrder (kiri, simpul saat ini, kanan), dan postOrder (kiri, kanan, simpul saat ini). Untuk penghapusan, deleteNode menangani empat kondisi: node daun (leaf), node dengan satu anak kanan, node dengan satu anak kiri, serta node beranak dua dengan menyalin nilai mostLeft dari subpohon kanan sebagai successor lalu menghapus node pengganti tersebut. Sementara itu, mostRight dan mostLeft menelusuri ujung kanan atau kiri, deleteTree menghapus seluruh node secara post-order hingga kembali menjadi Nil, size menjumlahkan seluruh node, dan height menghitung kedalaman cabang terpanjang dengan mengembalikan -1 saat pohon kosong.

File main.cpp untuk menjalankan program dengan variabel tree bertipe BinTree melalui createTree(tree) dan menjalankan perulangan menu berbasis do-while hingga pengguna memilih opsi 0. Melalui percabangan switch, pengguna dapat menambahkan node baru (insertNode bersama alokasi), menghapus nilai tertentu (deleteNode), mencari data beserta informasi relasinya (searchByData), serta menampilkan hasil preOrder, inOrder, dan postOrder. Menu juga menyediakan pemanggilan size, height, mostRight, mostLeft, dan deleteTree dengan pengecekan kondisi pohon kosong (isEmpty) pada operasi yang membutuhkan elemen agar program tidak mengakses pointer kosong.


## Unguided (Soal Latihan)

### 1. Unguided 1, 2, 3
1. Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut dalam file "bstree.h". Buatlah implementasi ADT Binary Search Tree pada file "bstree.cpp" dan cobalah hasil implementasi ADT pada file "main.cpp"
2. Buatlah fungsi untuk menghitung jumlah node dengan fungsi berikut.
- fungsi hitungJumlahNode(root:address) : integer
    - /* fungsi mengembalikan integer banyak node yanga da di dalam BST*/
- fungsi hitungTotalInfo(root:address, start:integer) : integer
    - /* fungsi mengembalikan jumlah (total) info dari node-node yang ada di dalam BST*/
- fungsi hitungKedalaman(root:address, start:integer) : integer
    - /* fungsi rekursif mengembalikan integer kedalaman maksimal dari binary tree */
3. Print tree secara pre-order dan post-order

### 1, 2, 3 bstree.h

```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

// Soal 1: Definisi tipe data ADT Binary Search Tree
typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

// Soal 2: Deklarasi fungsi perhitungan node, total info, dan kedalaman
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

// Soal 3: Deklarasi prosedur traversal pre-order dan post-order
void printPreorder(address root);
void printPostorder(address root);

#endif
```

### 1, 2, 3 bstree.cpp

```C++
#include "bstree.h"

// =======================================
// IMPLEMENTASI SOAL 1
// =======================================
// Soal 1: Implementasi alokasi node baru
address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = NULL;
    p->right = NULL;
    return p;
}

// Soal 1: Implementasi insert node ke dalam BST secara rekursif
void insertNode(address &root, infotype x) {
    if (root == NULL) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

// Soal 1: Implementasi pencarian node berdasarkan nilai info
address findNode(infotype x, address root) {
    if (root == NULL || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

// Soal 1: Implementasi cetak tree secara in-order (Left - Root - Right)
void printInorder(address root) {
    if (root == NULL) {
        return;
    }
    printInorder(root->left);
    cout << root->info << " - ";
    printInorder(root->right);
}

// =======================================
// IMPLEMENTASI SOAL 2
// =======================================
// Soal 2: Implementasi menghitung jumlah seluruh node pada BST
int hitungJumlahNode(address root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

// Soal 2: Implementasi menghitung total nilai info seluruh node pada BST
int hitungTotalInfo(address root, int start) {
    if (root == NULL) {
        return start;
    }
    int totalKiri = hitungTotalInfo(root->left, start);
    int totalKanan = hitungTotalInfo(root->right, 0);
    return root->info + totalKiri + totalKanan;
}

// Soal 2: Implementasi menghitung kedalaman maksimal BST
int hitungKedalaman(address root, int start) {
    if (root == NULL) {
        return start;
    }
    int kedalamanKiri = hitungKedalaman(root->left, start + 1);
    int kedalamanKanan = hitungKedalaman(root->right, start + 1);
    if (kedalamanKiri > kedalamanKanan) {
        return kedalamanKiri;
    }
    return kedalamanKanan;
}

// =======================================
// IMPLEMENTASI SOAL 3
// =======================================
// Soal 3: Implementasi cetak tree secara pre-order (Root - Left - Right)
void printPreorder(address root) {
    if (root == NULL) {
        return;
    }
    cout << root->info << " - ";
    printPreorder(root->left);
    printPreorder(root->right);
}

// Soal 3: Implementasi cetak tree secara post-order (Left - Right - Root)
void printPostorder(address root) {
    if (root == NULL) {
        return;
    }
    printPostorder(root->left);
    printPostorder(root->right);
    cout << root->info << " - ";
}
```

### mainSoal1.cpp

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    
    // Soal 1: Inisialisasi root, insert data ke BST, dan cetak in-order
    cout << "=======================================";
    cout << "\n             OUTPUT SOAL 1             ";
    cout << "\n=======================================\n";
    cout << "Hello World!" << endl;
    address root = NULL;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    printInorder(root);
    cout << endl;

    return 0;
}
```

### mainSoal2.cpp

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    
    // Soal 1: Inisialisasi root, insert data ke BST, dan cetak in-order
    cout << "=======================================";
    cout << "\n             OUTPUT SOAL 1             ";
    cout << "\n=======================================\n";
    cout << "Hello World!" << endl;
    address root = NULL;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    printInorder(root);
    cout << endl;

    // Soal 2: Menampilkan kedalaman maksimal, jumlah node, dan total nilai info
    cout << "\n";
    cout << "=======================================";
    cout << "\n             OUTPUT SOAL 2             ";
    cout << "\n=======================================\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;

    return 0;
}
```

### mainSoal3.cpp

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    
    // Soal 1: Inisialisasi root, insert data ke BST, dan cetak in-order
    cout << "=====================================================";
    cout << "\n  Nomor 3 Bentuk Pohon berbeda dengan nomor 1 dan 2  ";
    cout << "\n=====================================================\n";
    cout << "Hello World!" << endl;
    address root = NULL;

    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);
    insertNode(root, 7);

    printInorder(root);
    cout << endl;

    // Soal 2: Menampilkan kedalaman maksimal, jumlah node, dan total nilai info
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;

    // Soal 3: Menampilkan traversal pre-order dan post-order
    cout << "\n";
    cout << "=======================================";
    cout << "\n             OUTPUT SOAL 3             ";
    cout << "\n=======================================\n";
    cout << "PreOrder : ";
    printPreorder(root);
    cout << endl;

    cout << "PostOrder : ";
    printPostorder(root);
    cout << endl;

    return 0;
}
```

### Output Unguided 1 :
![Output Unguided 1](https://github.com/Henda-SP/Henda-Somantri-Praja-109082500066-Laporan-Praktikum-Struktur-Data/blob/main/Laprak%20Modul%2010/Output%20Unguided%201.png)

### Output Unguided 2 :
![Output Unguided 2](https://github.com/Henda-SP/Henda-Somantri-Praja-109082500066-Laporan-Praktikum-Struktur-Data/blob/main/Laprak%20Modul%2010/Output%20Unguided%202.png)

### Output Unguided 3 :
![Output Unguided 3](https://github.com/Henda-SP/Henda-Somantri-Praja-109082500066-Laporan-Praktikum-Struktur-Data/blob/main/Laprak%20Modul%2010/Output%20Unguided%203.png)

### Penjelasan Unguided 1, 2, dan 3
File bstree.h digunakan untuk mendefinisikan struktur dasar Abstract Data Type (ADT) Binary Search Tree berbasis linked list beserta seluruh deklarasi fungsi dan prosedur untuk Soal 1, Soal 2, dan Soal 3 dalam satu header. Pada bagian Soal 1, berkas ini menetapkan tipe infotype sebagai int, pointer address ke struct Node berisi info, left, dan right, serta prototipe alokasi, insertNode, findNode, dan printInorder.

Selanjutnya pada bagian yang sama, berkas ini mendaftarkan deklarasi fungsi perhitungan metrik untuk Soal 2 (hitungJumlahNode, hitungTotalInfo, dan hitungKedalaman) serta prosedur penelusuran tambahan untuk Soal 3 (printPreorder dan printPostorder). Seluruh antarmuka ini disatukan di bstree.h agar berkas implementasi dan berkas pengujian utama dapat menggunakan tipe data dan fungsi yang sama.

File bstree.cpp digunakan untuk mengimplementasikan seluruh logika ADT Binary Search Tree secara rekursif untuk Soal 1 hingga Soal 3 berdasarkan deklarasi pada bstree.h. Untuk Soal 1, alokasi memesan simpul baru dengan new Node dan mengosongkan left serta right, insertNode menempatkan nilai lebih kecil ke kiri dan lebih besar ke kanan, findNode mencari simpul sesuai nilai info, dan printInorder mencetak simpul dengan urutan left–root–right.

Untuk Soal 2 dan Soal 3, berkas ini melengkapi operasi pohon melalui hitungJumlahNode untuk menjumlahkan seluruh simpul, hitungTotalInfo untuk mengakumulasi nilai info bersama parameter start, serta hitungKedalaman untuk mencari kedalaman terbesar antara cabang kiri dan kanan. Bagian akhirnya mengimplementasikan printPreorder (root–left–right) dan printPostorder (left–right–root) guna menyajikan urutan kunjungan simpul yang berbeda.

File mainSoal1.cpp digunakan untuk menguji pembentukan struktur Binary Search Tree dan pencetakan in-order. Program menginisialisasi address root = NULL, menyisipkan deretan angka (1, 2, 6, 4, 5, 3, 6, 7) melalui pemanggilan insertNode berulang, lalu menampilkan hasilnya ke layar menggunakan printInorder(root). Karena nilai 6 dimasukkan dua kali dan percabangan insertNode hanya memproses kondisi kurang dari atau lebih dari, nilai duplikat kedua tidak membentuk simpul tambahan.

File mainSoal2.cpp digunakan untuk menguji fungsi perhitungan kedalaman, jumlah simpul, dan total nilai info pada pohon yang dibentuk dari urutan data yang sama seperti unguided 1. Setelah menyisipkan nilai-nilai tersebut ke root dan mencetak hasil printInorder(root), program memanggil hitungKedalaman(root, 0), hitungJumlahNode(root), dan hitungTotalInfo(root, 0) lalu mencetak tiap hasilnya ke layar. Pengujian ini memperlihatkan bagaimana ketiga fungsi tersebut membaca struktur pohon yang sama untuk menghasilkan ringkasan ukuran dan nilai data.

File mainSoal3.cpp digunakan untuk menguji strtuktur tree dengan urutan penyisipan berbeda (6, 4, 2, 5, 1, 3, 7) sekaligus menampilkan hasil penelusuran pre-order dan post-order. Di dalamnya, program menjalankan printInorder(root), menampilkan nilai hitungKedalaman, hitungJumlahNode, dan hitungTotalInfo, lalu menutup pengujian dengan mencetak urutan simpul melalui printPreorder(root) dan printPostorder(root). Perbedaan urutan insert pada berkas ini membuat bentuk dan kedalaman pohon berubah dibandingkan unguided 1 dan unguided 2 sebelumnya.

## Kesimpulan
Berdasarkan dasar teori serta implementasi pada latihan Guided dan Unguided, struktur data tree, khususnya Binary Search Tree (BST) mengimplementasikan data secara hierarkis mulai dari simpul root hingga leaf sehingga proses pencarian, penyisipan, dan penelusuran data dapat berjalan lebih terarah dibanding struktur linier. Aturan penempatan nilai yang lebih kecil ke subpohon kiri dan lebih besar ke subpohon kanan memungkinkan navigasi cabang secara terstruktur, seperti implementasi Guided yang dilengkapi operasi penghapusan simpul maupun Unguided yang berfokus pada pembentukan ADT berbasis linked list, perhitungan jumlah simpul, total nilai info, kedalaman maksimum, serta penelusuran pre-order, in-order, dan post-order.

Pengujian pada program juga menunjukkan bahwa urutan penyisipan data berpengaruh langsung terhadap bentuk pohon, kedalaman, serta urutan keluaran traversal yang dihasilkan. Selain itu, penggunaan rekursi dengan base case yang tepat serta pengecekan kondisi pohon kosong menjaga agar proses penelusuran, perhitungan, dan manipulasi simpul berjalan aman tanpa kesalahan.


## Referensi
<br> [1] Wijoyo, A. (2024). Pemanfaatan Pohon Biner untuk Pemrosesan Data Efisien. JRIIN: Jurnal Riset Informatika dan Inovasi, 2(2), 144–146. https://jurnalmahasiswa.com/index.php/jriin/article/download/1264/755
<br> [2] Sahyuni, I., dkk. (2026). Penting Struktur Data Tree dalam Mengelolah Data Komputer. Jejak Digital: Jurnal Ilmiah Multidisiplin, 2(4), 5046–5049. https://indojurnal.com/index.php/jejakdigital/article/view/3099