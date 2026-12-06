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