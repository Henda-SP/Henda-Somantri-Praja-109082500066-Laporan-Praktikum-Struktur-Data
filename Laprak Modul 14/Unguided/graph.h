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