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