#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

#include "graph.h"
#include <string>
#include <fstream>

bool loadGraphFromFile(Graph& graph);
bool saveGraphToFile(const Graph& graph);
bool saveResults(const Graph& graph);
std::string formatTimeMicroseconds(long long microseconds);
std::string addTxtExtension(const std::string& filename);
bool loadPrettyFormat(std::ifstream& file, Graph& graph, const std::string& firstLine);

#endif