#include "menu.h"
#include <iostream>
#include <limits>
#include <string>
#include <sstream>

using namespace std;

void displayMainMenu() {
    cout << "\n========== ГЛАВНОЕ МЕНЮ ==========\n";
    cout << "1. Создать граф\n";
    cout << "2. Загрузить граф из файла\n";
    cout << "3. Сохранить граф в файл\n";
    cout << "4. Вывести граф\n";
    cout << "5. Выполнить алгоритм Флойда\n";
    cout << "6. Сохранить результат\n";
    cout << "7. Выход\n";
    cout << "==================================\n";
    cout << "Выберите действие: ";
}

int getValidatedInput(int min, int max) {
    string input;

    while (true) {
        cin >> input;
        bool hasLetters = false;
        bool hasDigits = false;

        for (char c : input) {
            if (isalpha(c)) {
                hasLetters = true;
            }
            if (isdigit(c)) {
                hasDigits = true;
            }
        }

        if (hasLetters && hasDigits) {
            cout << "Ошибка! Введено некорректное значение. Введите число от " << min << " до " << max << ": ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        stringstream ss(input);
        int choice;

        if (ss >> choice && ss.eof()) {
            if (choice >= min && choice <= max) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return choice;
            }
        }

        cout << "Ошибка! Введите число от " << min << " до " << max << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void executeFloydAlgorithm(Graph& graph) {
    cout << "\n=== ВЫПОЛНЕНИЕ АЛГОРИТМА ФЛОЙДА ===\n";

    graph.printGraph();

    graph.floydWarshall();

    graph.printShortestPaths();

    cout << "\nАнализ результатов:\n";
    const auto& paths = graph.getShortestPaths();
    for (int i = 0; i < graph.getVertices(); i++) {
        for (int j = 0; j < graph.getVertices(); j++) {
            if (i != j) {
                long long distance = paths[i][j];
                if (distance == Graph::INF) {
                    cout << "Путь из " << i << " в " << j << ": нет\n";
                }
                else {
                    cout << "Путь из " << i << " в " << j << ": " << distance << "\n";
                }
            }
        }
    }
}

bool createGraphMenu(Graph& graph) {
    cout << "\n=== СОЗДАНИЕ ГРАФА ===\n";

    int vertices;
    cout << "Введите количество вершин (2-20): ";
    vertices = getValidatedInput(2, 20);

    int typeChoice;
    cout << "\nТип графа:\n";
    cout << "1. Взвешенный\n";
    cout << "2. Невзвешенный\n";
    cout << "Выберите тип: ";
    typeChoice = getValidatedInput(1, 2);
    bool weighted = (typeChoice == 1);

    cout << "\nОриентация графа:\n";
    cout << "1. Ориентированный\n";
    cout << "2. Неориентированный\n";
    cout << "Выберите тип: ";
    typeChoice = getValidatedInput(1, 2);
    bool directed = (typeChoice == 1);

    graph = Graph(vertices, weighted, directed);

    cout << "\nСпособ заполнения графа:\n";
    cout << "1. Автоматическая генерация\n";
    cout << "2. Ручной ввод\n";
    cout << "Выберите способ: ";
    int fillChoice = getValidatedInput(1, 2);

    if (fillChoice == 1) {
        int maxWeight = 10;
        if (weighted) {
            cout << "Введите максимальный вес ребра (1-100): ";
            maxWeight = getValidatedInput(1, 100);
        }
        graph.generateRandomGraph(maxWeight);
        cout << "Граф успешно сгенерирован!\n";
        graph.printGraph();
    }
    else {
        cout << "\n=== РУЧНОЙ ВВОД РЕБЕР ===\n";
        cout << "Для выхода введите -1 для любой из вершин\n";
        cout << "Формат ввода:\n";
        if (weighted) {
            cout << "  из_вершины в_вершину вес\n";
            cout << "  Пример: 0 3 10  (ребро из 0 в 3 с весом 10)\n";
        }
        else {
            cout << "  из_вершины в_вершину\n";
            cout << "  Пример: 0 3  (ребро из 0 в 3 с весом 1)\n";
        }
        cout << "  0 означает отсутствие ребра\n";
        cout << "  Петли (0 0) не допускаются\n\n";

        while (true) {
            cout << "Введите ребро: ";
            string input;
            getline(cin, input);

            if (input.empty()) {
                continue;
            }

            stringstream ss(input);
            int from, to;
            long long weight = 1;

            if (!(ss >> from)) {
                cout << "Ошибка ввода! Введите число для первой вершины.\n";
                continue;
            }
            if (from == -1) break;

            if (!(ss >> to)) {
                cout << "Ошибка ввода! Введите число для второй вершины.\n";
                continue;
            }
            if (to == -1) break;

            if (from < 0 || from >= vertices || to < 0 || to >= vertices) {
                cout << "Ошибка: номера вершин должны быть от 0 до " << vertices - 1 << "!\n";
                continue;
            }

            if (from == to) {
                cout << "Ошибка: петли (ребра из вершины в себя) не допускаются!\n";
                continue;
            }

            if (weighted) {
                if (!(ss >> weight)) {
                    cout << "Ошибка ввода! Введите корректный вес (целое число).\n";
                    continue;
                }
                if (weight < 1) {
                    cout << "Ошибка: вес должен быть положительным числом!\n";
                    continue;
                }
            }

            string extra;
            if (ss >> extra) {
                cout << "Ошибка: лишние данные в строке!\n";
                continue;
            }

            if (weight == 0) {
                weight = Graph::INF;
            }

            graph.setEdge(from, to, weight);
            if (weight == Graph::INF) {
                cout << "Ребро " << from << "-" << to << " не добавлено (0 означает отсутствие ребра)\n";
            }
            else {
                cout << "Ребро " << from << "-" << to << " с весом " << weight << " добавлено!\n";
            }
        }
        graph.printGraph();
    }
    return true;
}