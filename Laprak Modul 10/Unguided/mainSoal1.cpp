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