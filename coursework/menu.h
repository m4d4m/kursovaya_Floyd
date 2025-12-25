#ifndef MENU_H
#define MENU_H

#include "graph.h"

void displayMainMenu();
int getValidatedInput(int min, int max);
bool createGraphMenu(Graph& graph);
void executeFloydAlgorithm(Graph& graph);

#endif