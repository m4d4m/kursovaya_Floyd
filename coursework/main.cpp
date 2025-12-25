#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <locale>
#include <chrono>
#include "graph.h"
#include "file_operations.h"
#include "menu.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    cout << "\n\n\tКурсовая работа по теме : \"Реализация алгоритма Флойда\"\n\n\n";
    cout << "                              Выполнила:\n";
    cout << "                                  студентка группы 24ВВВ1\n";
    cout << "                                  Винникова Е.С.\n\n";
    cout << "                              Принял :\n";
    cout << "                                  к.т.н., доцент Юрова О.В.\n\n";

    Graph graph;
    bool graphCreated = false;

    while (true) {
        displayMainMenu();
        int choice = getValidatedInput(1, 7);
        switch (choice) {
        case 1:
            graphCreated = createGraphMenu(graph);
            break;
        case 2:
            if (loadGraphFromFile(graph)) {
                graphCreated = true;
                cout << "Граф успешно загружен!\n";
                graph.printGraph();
            }
            break;
        case 3:
            if (graphCreated) {
                saveGraphToFile(graph);
            }
            else {
                cout << "Сначала создайте или загрузите граф!\n";
            }
            break;
        case 4:
            if (graphCreated) {
                graph.printGraph();
            }
            else {
                cout << "Сначала создайте или загрузите граф!\n";
            }
            break;
        case 5:
            if (graphCreated) {
                executeFloydAlgorithm(graph);
            }
            else {
                cout << "Сначала создайте или загрузите граф!\n";
            }
            break;
        case 6:
            if (graphCreated) {
                saveResults(graph);
            }
            else {
                cout << "Сначала создайте или загрузите граф!\n";
            }
            break;
        case 7:
            cout << "Выход из программы...\n";
            return 0;
        }
    }
    return 0;
}