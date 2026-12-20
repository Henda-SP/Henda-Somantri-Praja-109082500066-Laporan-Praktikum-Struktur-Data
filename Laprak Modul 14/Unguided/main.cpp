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