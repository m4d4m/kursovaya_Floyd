#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <chrono>

class Graph {
private:
    int vertices;
    bool weighted;
    bool directed;
    std::vector<std::vector<long long>> adjacencyMatrix;  
    std::vector<std::vector<long long>> shortestPaths;    
    bool floydExecuted;
    long long executionTimeMicroseconds;  

public:
    static const long long INF = 1000000000LL;  

    Graph();
    Graph(int v, bool w, bool d);

    void initializeGraph();
    void printGraph() const;
    void printShortestPaths() const;
    void floydWarshall();
    void generateRandomGraph(int maxWeight = 100);
    void setEdge(int from, int to, long long weight);
    long long getEdge(int from, int to) const;

    int getVertices() const { return vertices; }
    bool isWeighted() const { return weighted; }
    bool isDirected() const { return directed; }
    bool isFloydExecuted() const { return floydExecuted; }
    long long getExecutionTime() const { return executionTimeMicroseconds; }

    void setVertices(int v) { vertices = v; }
    void setWeighted(bool w) { weighted = w; }
    void setDirected(bool d) { directed = d; }

    const std::vector<std::vector<long long>>& getAdjacencyMatrix() const { return adjacencyMatrix; }
    const std::vector<std::vector<long long>>& getShortestPaths() const { return shortestPaths; }
};

#endif