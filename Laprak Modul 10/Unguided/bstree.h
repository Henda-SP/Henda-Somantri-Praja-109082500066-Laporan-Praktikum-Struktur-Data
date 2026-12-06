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