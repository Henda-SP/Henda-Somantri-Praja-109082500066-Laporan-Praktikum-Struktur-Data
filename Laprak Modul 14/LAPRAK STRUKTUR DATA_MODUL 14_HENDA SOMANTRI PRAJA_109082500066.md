# <h1 align="center">LAPORAN PRAKTIKUM MODUL 14 - GRAPH</h1>
<h3 align="center">HENDA SOMANTRI PRAJA - 109082500066</h3>

## Dasar Teori
Graph merupakan struktur data non-linier yang tersusun atas kumpulan simpul (vertex atau node) dan sisi (edge) yang menyatakan hubungan antar simpul tersebut [1,2]. Tidak seperti struktur pohon yang memiliki akar dan hierarki ketat, graph mampu memodelkan relasi jaringan yang lebih fleksibel, termasuk hubungan dua arah (undirected) maupun siklus, sehingga banyak dipakai untuk pemetaan rute dan analisis keterhubungan [1,2].

### A. Konsep Dasar Graph dan Representasi Adjacency List<br/>
#### 1. Pengertian dan Karakteristik Graph
Graph terdiri dari himpunan node yang merepresentasikan entitas serta edge yang menghubungkan pasangan node sesuai aturan masalahnya [1,2]. Pada graph tak-berarah, setiap sisi berlaku simetris di kedua ujungnya, sedangkan penanda status kunjungan sering disertakan agar proses pembacaan struktur tidak terjebak pada jalur yang berulang [1,2].
#### 2. Representasi Adjacency List
Adjacency list menyimpan daftar tetangga secara langsung pada tiap simpul, biasanya diwujudkan melalui struktur linked list agar penambahan node maupun sisi lebih luwes [1]. Dibandingkan matriks ketetanggaan yang mengalokasikan ruang tetap untuk seluruh pasangan simpul, pendekatan ini lebih hemat memori pada graph yang relatif jarang (sparse) [1,2].

### B. Penelusuran Graph (BFS dan DFS) <br/>
#### 1. Breadth-First Search (BFS)
BFS menelusuri graph lapis demi lapis dengan mendahulukan seluruh simpul bertetangga pada jarak terdekat sebelum bergerak lebih jauh [1,2]. Mekanisme antrean (queue) berprinsip FIFO menjaga urutan kunjungan tetap teratur, sehingga pendekatan ini sering dijadikan rujukan awal untuk pencarian jalur terpendek pada graph tidak berbobot [2].
#### 2. Depth-First Search (DFS)
DFS menelusuri satu cabang sejauh mungkin ke arah kedalaman sebelum melakukan backtrack ke simpul sebelumnya [1,2]. Pola ini bertumpu pada struktur stack (atau rekursi) berprinsip LIFO dan berguna untuk memeriksa keterjangkauan, komponen terhubung, serta pola percabangan pada struktur jaringan [1,2].
#### 3. Perbandingan BFS dan DFS
Perbedaan utama BFS dan DFS terletak pada urutan prioritas ekspansi simpul yang menghasilkan jejak penelusuran berbeda pada graph yang sama [1,2]. Pada keduanya, pengaturan ulang status kunjungan sebelum traversal dijalankan menjadi syarat agar hasil pengujian berulang tetap konsisten [1].

## Guided (Contoh Soal)

### 1. Guided 1

### 1.1 graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode 
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge 
{
    adrNode Node;
    adrEdge Next;
};

struct Graph 
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```

### 1.2 graph.cpp

```C++
#include "graph.h"
#include <iostream>
#include <queue> //library queue untuk BFS
#include <stack> //library stack untuk DFS

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

// prosedur untuk menghubungkan dua Node (Undirected Graph)
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

// prosedur untuk memutuskan hubungan dua node
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus di awal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus di tengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

// Traversal Depth First Search / DFS (Menggunakan Stack)
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```

### 1.3 main.cpp

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```

### Penjelasan
File graph.h digunakan sebagai berkas header yang mendefinisikan struktur data graf tak-berarah berbasis adjacency list (ElmNode, ElmEdge, dan Graph) beserta alias tipe data infoGraph, adrNode, dan adrEdge serta deklarasi seluruh fungsi dan prosedur pembuatan, alokasi, pencarian, penghubungan, pemutusan, penghapusan, pencetakan, reset status kunjungan, dan penelusuran BFS maupun DFS. Hasilnya adalah tersedianya antarmuka modular yang terlindungi dari include ganda lewat #ifndef GRAPH_H.

File graph.cpp digunakan untuk mengimplementasikan seluruh primitif graf dari graph.h guna mengelola simpul dan sisi dua arah secara dinamis di memori, termasuk penyisipan edge dengan pola insert first, pembersihan incoming dan outgoing edge saat DeleteNode dijalankan, serta penelusuran BFS berbasis queue dan DFS berbasis stack dari pustaka standar. Hasilnya adalah terbentuknya adjacency list yang dapat diperbarui dan ditelusuri dari simpul awal.

File main.cpp digunakan sebagai program utama untuk menginisialisasi dan menguji graf berisi simpul A hingga F beserta delapan sisi penghubungnya, lalu menampilkan adjacency list, hasil BFS dan DFS dari A, penghapusan simpul E, serta pengecekan ulang kondisi graf dan hasil traversal setelah penghapusan. Hasilnya adalah keluaran terstruktur yang memperlihatkan perubahan daftar ketetanggaan dan jalur penelusuran sebelum dan sesudah simpul E dihapus.


## Unguided (Soal Latihan)

### 1. Unguided 1, 2, 3
1. Buatlah ADT Graph tidak berarah file "graph.h"
    - Buatlah implementasi ADT Graph pada file "graph.cpp" dan cobalah hasil implementasi ADT pada file "main.cpp"
2. Buatlah prosedur untuk menampilkan hasil penelusuran DFS
    - prosedur PrintDFS (Graph G, adrNode N)
3. Buatlah prosedur untuk menampilkan hasil penelusuran BFS
    - prosedur PrintBFS (Graph G, adrNode N)

### 1, 2, 3 graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

// =================================================================
// PROGRAM 1: Definisi Tipe, ADT Stack dan Queue , serta ADT Graph
// =================================================================
typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

// ADT Stack (berbasis linked list) untuk DFS
struct StackNode
{
    adrNode data;
    StackNode *Next;
};

struct Stack
{
    StackNode *Top;
};

// ADT Queue (berbasis linked list) untuk BFS
struct QueueNode
{
    adrNode data;
    QueueNode *Next;
};

struct Queue
{
    QueueNode *Front;
    QueueNode *Rear;
};

// Primitif Stack
void CreateStack(Stack &S);
bool IsEmptyStack(Stack S);
void Push(Stack &S, adrNode N);
adrNode Pop(Stack &S);

// Primitif Queue
void CreateQueue(Queue &Q);
bool IsEmptyQueue(Queue Q);
void Enqueue(Queue &Q, adrNode N);
adrNode Dequeue(Queue &Q);

// Primitif Graph
void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph X);
adrEdge AlokasiEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);

// =================================================================
// PROGRAM 2: Deklarasi Prosedur Penelusuran DFS
// =================================================================
void PrintDFS(Graph G, adrNode N);

// =================================================================
// PROGRAM 3: Deklarasi Prosedur Penelusuran BFS
// =================================================================
void PrintBFS(Graph G, adrNode N);

#endif
```

### 1, 2, 3 graph.cpp

```C++
#include "graph.h"
#include <iostream>

using namespace std;

// =================================================================
// PROGRAM 1: Implementasi Stack dan Queue, serta ADT Graph
// =================================================================
void CreateStack(Stack &S)
{
    S.Top = NULL;
}

bool IsEmptyStack(Stack S)
{
    return (S.Top == NULL);
}

void Push(Stack &S, adrNode N)
{
    StackNode *baru = new StackNode;
    baru->data = N;
    baru->Next = S.Top;
    S.Top = baru;
}

adrNode Pop(Stack &S)
{
    if (IsEmptyStack(S))
        return NULL;

    StackNode *hapus = S.Top;
    adrNode hasil = hapus->data;
    S.Top = hapus->Next;
    delete hapus;
    return hasil;
}

void CreateQueue(Queue &Q)
{
    Q.Front = NULL;
    Q.Rear = NULL;
}

bool IsEmptyQueue(Queue Q)
{
    return (Q.Front == NULL);
}

void Enqueue(Queue &Q, adrNode N)
{
    QueueNode *baru = new QueueNode;
    baru->data = N;
    baru->Next = NULL;

    if (IsEmptyQueue(Q))
    {
        Q.Front = baru;
        Q.Rear = baru;
    }
    else
    {
        Q.Rear->Next = baru;
        Q.Rear = baru;
    }
}

adrNode Dequeue(Queue &Q)
{
    if (IsEmptyQueue(Q))
        return NULL;

    QueueNode *hapus = Q.Front;
    adrNode hasil = hapus->data;
    Q.Front = hapus->Next;
    if (Q.Front == NULL)
    {
        Q.Rear = NULL;
    }
    delete hapus;
    return hasil;
}

void CreateGraph(Graph &G)
{
    G.First = NULL;
}

adrNode AlokasiNode(infoGraph X)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = X;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

adrEdge AlokasiEdge(adrNode N)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = N;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

void InsertNode(Graph &G, infoGraph X)
{
    adrNode nodeBaru = AlokasiNode(X);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

adrNode FindNode(Graph G, infoGraph X)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == X)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

void ConnectNode(adrNode N1, adrNode N2)
{
    if (N1 != NULL && N2 != NULL)
    {
        adrEdge Edge1 = AlokasiEdge(N2);
        Edge1->Next = N1->firstEdge;
        N1->firstEdge = Edge1;

        adrEdge Edge2 = AlokasiEdge(N1);
        Edge2->Next = N2->firstEdge;
        N2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " ";
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// =================================================================
// PROGRAM 2: Implementasi Penelusuran DFS
// =================================================================
void PrintDFS(Graph G, adrNode N)
{
    if (N == NULL)
        return;

    ResetVisited(G);
    Stack Stak;
    CreateStack(Stak);
    Push(Stak, N);

    cout << "DFS Traversal: ";
    while (!IsEmptyStack(Stak))
    {
        adrNode nodeBantu = Pop(Stak);

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Push(Stak, edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}

// =================================================================
// PROGRAM 3: Implementasi Penelusuran BFS
// =================================================================
void PrintBFS(Graph G, adrNode N)
{
    if (N == NULL)
        return;

    ResetVisited(G);
    Queue Qyu;
    CreateQueue(Qyu);

    Enqueue(Qyu, N);
    N->visited = 1;

    cout << "BFS Traversal: ";
    while (!IsEmptyQueue(Qyu))
    {
        adrNode nodeBantu = Dequeue(Qyu);
        cout << nodeBantu->info << " - ";

        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Enqueue(Qyu, edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}
```

### 1, 2, 3 main.cpp

```C++
#include "graph.h"
#include <iostream>

using namespace std;

int main()
{
    // =================================================================
    // PROGRAM 1: Inisialisasi, Insert, dan Connect Node
    // =================================================================
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode Gnode = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, Gnode);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(Gnode, H);

    cout << "================================================" << endl;
    cout << "      SOAL 1 - REPRESENTASI ADJACENCY LIST      " << endl;
    cout << "================================================" << endl;
    PrintInfoGraph(G);
    cout << endl;

    
    // =================================================================
    // PROGRAM 2: Mencetak Hasil Penelusuran DFS
    // =================================================================
    cout << "================================================" << endl;
    cout << "         SOAL 2 - HASIL PENELUSURAN DFS        " << endl;
    cout << "================================================" << endl;
    PrintDFS(G, A);

    // =================================================================
    // PROGRAM 3: Mencetak Hasil Penelusuran BFS
    // =================================================================
    cout << "\n================================================" << endl;
    cout << "         SOAL 3 - HASIL PENELUSURAN BFS         " << endl;
    cout << "================================================" << endl;
    PrintBFS(G, A);

    return 0;
}
```

### Output Unguided 1, 2, 3 :
![Output Unguided 1, 2, 3](https://github.com/Henda-SP/Henda-Somantri-Praja-109082500066-Laporan-Praktikum-Struktur-Data/blob/main/Laprak%20Modul%2014/Output%20Unguided%201%2C%202%2C%203.png)

### Penjelasan Unguided 1
File graph.h dipakai sebagai berkas header yang mendefinisikan struktur graf tak-berarah berbasis adjacency list (ElmNode, ElmEdge, dan Graph), struktur ADT stack dan queue berbasis linked list (StackNode, Stack, QueueNode, dan Queue), alias tipe data infoGraph, adrNode, dan adrEdge, serta deklarasi primitif dasar seperti CreateGraph, InsertNode, ConnectNode, FindNode, PrintInfoGraph, ResetVisited, dan operasi Push/Pop maupun Enqueue/Dequeue yang terlindungi dari include ganda lewat #ifndef GRAPH_H.

File graph.cpp mengimplementasikan seluruh alokasi simpul dan sisi, penyisipan sisi dua arah dengan pola insert first, pencarian simpul, reset status kunjungan, serta pengelolaan memori dinamis stack dan queue manual tanpa pustaka standar tambahan.

Sementara itu, main.cpp menginisialisasi graf, memasukkan simpul A sampai H, menghubungkan sepuluh sisi lewat ConnectNode, lalu mencetak adjacency list untuk Soal 1 sehingga susunan tetangga tiap simpul bisa langsung dicek terhadap ilustrasi modul.

### Penjelasan Unguided 2
File graph.h mendeklarasikan prosedur PrintDFS(Graph G, adrNode N) agar proses DFS dapat dipanggil dari berkas utama menggunakan pointer simpul yang sudah ditemukan.

File graph.cpp mengimplementasikan PrintDFS dengan mereset status visited terlebih dahulu, lalu memakai ADT stack manual (CreateStack, Push, Pop, IsEmptyStack) untuk menelusuri cabang secara LIFO sambil membebaskan simpul pembungkus saat di-pop dan menandai simpul yang baru dikunjungi.

Di main.cpp, bagian ini memanggil PrintDFS(G, A) setelah adjacency list tercetak, menghasilkan urutan kunjungan DFS dari simpul A yang konsisten dengan daftar tetangga hasil insert first.

### Penjelasan Unguided 3
File graph.h mendeklarasikan prosedur PrintBFS(Graph G, adrNode N) agar proses BFS dapat dipanggil dari berkas utama menggunakan pointer simpul yang sudah ditemukan.

File graph.cpp menjalankan PrintBFS dengan mengembalikan nilai visited ke nol lalu memanfaatkan ADT queue manual (CreateQueue, Enqueue, Dequeue, IsEmptyQueue) berbasis linked list untuk memproses simpul tingkat demi tingkat secara FIFO tanpa bergantung pada library queue.

Di main.cpp, bagian ini memanggil PrintBFS(G, A) setelah adjacency list tercetak dan hasil print DFS, menghasilkan urutan kunjungan DFS dari simpul A.

## Kesimpulan
Graph merupakan fondasi pemodelan relasi yang jauh lebih luwes dibanding struktur data linier maupun hierarkis, karena mampu menangkap hubungan saling terhubung, arah dua sisi, hingga siklus dalam satu jaringan simpul dan sisi. Pemahaman utamanya bukan sekadar menyimpan daftar pasangan titik, melainkan menyadari bagaimana cara representasi, seperti adjacency list untuk menentukan efisiensi ruang, kemudahan pembaruan relasi, dan keterbacaan jalur antar entitas pada ukuran data yang berubah-ubah.

Di atas struktur tersebut, algoritma penelusuran seperti BFS dan DFS memberi cara pandang berbeda dalam membaca jaringan: BFS memetakan jangkauan secara bertahap dari jarak terdekat lewat antrean FIFO, sedangkan DFS menyelami kedalaman satu jalur sebelum kembali lewat tumpukan LIFO. Keduanya memperlihatkan bahwa hasil analisis graf sangat bergantung pada urutan prioritas ekspansi serta pengelolaan status kunjungan, sehingga pemahaman konsep graph pada akhirnya terletak pada ketepatan menyelaraskan bentuk data dengan tujuan penelusuran.


## Referensi
<br> [1] Prasetyo, T. B., Sintiari, N. L. D., & Telaumbanua, K. (2026). Analisis Komparatif Pola Traversal BFS dan DFS pada Graf Tidak Berbobot. Jurnal Sifo Mikroskil (JSM), 27(1). https://ejurnal.mikroskil.ac.id/index.php/jsm/article/view/1941/pdf
<br> [2] ResearchGate. (2025). Comparison of Breadth-First Search (BFS) and Depth-First Search (DFS) Algorithms for Shortest Search in Campus Labyrinth. Journal of Enhanced Studies in Informatics and Computer Applications, 2(2), 43–51. https://www.researchgate.net/publication/394603010_Comparison_of_Breadth-First_Search_BFS_and_Depth-First_Search_DFS_Algorithms_for_Shortest_Search_in_Campus_Labyrinth