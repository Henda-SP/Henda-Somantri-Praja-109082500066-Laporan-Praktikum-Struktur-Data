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