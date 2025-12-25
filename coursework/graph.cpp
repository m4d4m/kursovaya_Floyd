#include "graph.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;
using namespace std::chrono;

const long long Graph::INF;  

Graph::Graph() : vertices(0), weighted(false), directed(false), floydExecuted(false), executionTimeMicroseconds(0) {
    srand(static_cast<unsigned int>(time(nullptr)));
}

Graph::Graph(int v, bool w, bool d) : vertices(v), weighted(w), directed(d), floydExecuted(false), executionTimeMicroseconds(0) {
    srand(static_cast<unsigned int>(time(nullptr)));
    initializeGraph();
}

void Graph::initializeGraph() {
    adjacencyMatrix.resize(vertices, vector<long long>(vertices, INF));
    shortestPaths.resize(vertices, vector<long long>(vertices, INF));

    for (int i = 0; i < vertices; i++) {
        adjacencyMatrix[i][i] = 0;
        shortestPaths[i][i] = 0;
    }
}

void Graph::printGraph() const {
    cout << "\n=== Матрица смежности графа ===\n";
    cout << "Вершин: " << vertices << endl;
    cout << "Взвешенный: " << (weighted ? "Да" : "Нет") << endl;
    cout << "Ориентированный: " << (directed ? "Да" : "Нет") << endl;
    cout << endl;

    cout << "    ";
    for (int i = 0; i < vertices; i++) {
        cout << setw(4) << i;
    }
    cout << "\n";

    for (int i = 0; i < vertices; i++) {
        cout << setw(4) << i;
        for (int j = 0; j < vertices; j++) {
            if (adjacencyMatrix[i][j] == INF) {
                cout << setw(4) << "0";  
            }
            else {
                cout << setw(4) << adjacencyMatrix[i][j];
            }
        }
        cout << endl;
    }
}

void Graph::printShortestPaths() const {
    if (!floydExecuted) {
        cout << "Алгоритм Флойда еще не был выполнен!\n";
        return;
    }

    cout << "\n=== Матрица кратчайших путей (Флойд) ===\n";
    cout << "    ";
    for (int i = 0; i < vertices; i++) {
        cout << setw(4) << i;
    }
    cout << "\n";

    for (int i = 0; i < vertices; i++) {
        cout << setw(4) << i;
        for (int j = 0; j < vertices; j++) {
            if (shortestPaths[i][j] == INF) {
                cout << setw(4) << "0";  
            }
            else {
                cout << setw(4) << shortestPaths[i][j];
            }
        }
        cout << endl;
    }
}

void Graph::floydWarshall() {
    auto start = high_resolution_clock::now();

    shortestPaths = adjacencyMatrix;

    for (int i = 0; i < vertices; i++) {
        shortestPaths[i][i] = 0;
    }

    for (int k = 0; k < vertices; k++) {
        for (int i = 0; i < vertices; i++) {
            for (int j = 0; j < vertices; j++) {
                if (i == j) continue;
                if (k == i || k == j) continue;
                if (shortestPaths[i][k] != INF && shortestPaths[k][j] != INF) {
                    if (shortestPaths[i][j] > shortestPaths[i][k] + shortestPaths[k][j]) {
                        shortestPaths[i][j] = shortestPaths[i][k] + shortestPaths[k][j];
                    }
                }
            }
        }
    }

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    executionTimeMicroseconds = duration.count();

    floydExecuted = true;
    cout << "Алгоритм Флойда успешно выполнен!\n";
    cout << "Время выполнения: " << executionTimeMicroseconds << " микросекунд\n";
}

void Graph::generateRandomGraph(int maxWeight) {
    if (vertices <= 0) return;

    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (i == j) {
                adjacencyMatrix[i][j] = 0;
            }
            else {
                if (weighted) {
                    if (rand() % 4 > 0) {
                        adjacencyMatrix[i][j] = rand() % maxWeight + 1;
                    }
                    else {
                        adjacencyMatrix[i][j] = INF;
                    }
                }
                else {
                    if (rand() % 4 > 0) {
                        adjacencyMatrix[i][j] = 1;
                    }
                    else {
                        adjacencyMatrix[i][j] = INF;
                    }
                }

                if (!directed) {
                    adjacencyMatrix[j][i] = adjacencyMatrix[i][j];
                }
            }
        }
    }

    floydExecuted = false;
    executionTimeMicroseconds = 0;
}

void Graph::setEdge(int from, int to, long long weight) {
    if (from >= 0 && from < vertices && to >= 0 && to < vertices) {
        adjacencyMatrix[from][to] = weight;
        if (!directed) {
            adjacencyMatrix[to][from] = weight;
        }
        floydExecuted = false;
        executionTimeMicroseconds = 0;
    }
}

long long Graph::getEdge(int from, int to) const {
    if (from >= 0 && from < vertices && to >= 0 && to < vertices) {
        return adjacencyMatrix[from][to];
    }
    return INF;
}