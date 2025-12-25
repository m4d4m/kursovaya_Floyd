#include "file_operations.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <algorithm>

using namespace std;

bool loadGraphFromFile(Graph& graph) {
    string filename;
    cout << "Введите имя файла для загрузки: ";
    cin >> filename;

    if (filename.length() < 4 || filename.substr(filename.length() - 4) != ".txt") {
        cout << "Предупреждение: файл должен иметь расширение .txt\n";
    }

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл " << filename << "\n";
        return false;
    }

    string firstLine;
    getline(file, firstLine);

    return loadPrettyFormat(file, graph, firstLine);
}

bool loadPrettyFormat(ifstream& file, Graph& graph, const string& firstLine) {
    string line;
    int vertices = 0;
    bool weighted = false, directed = false;

    vector<string> lines;
    lines.push_back(firstLine);
    while (getline(file, line)) {
        lines.push_back(line);
    }

    for (size_t idx = 0; idx < lines.size(); idx++) {
        line = lines[idx];

        if (line.find("Количество вершин:") != string::npos) {
            size_t pos = line.find(":");
            if (pos != string::npos) {
                string numStr = line.substr(pos + 1);
                numStr.erase(remove(numStr.begin(), numStr.end(), ' '), numStr.end());
                vertices = stoi(numStr);
            }
        }
        else if (line.find("Взвешенный граф:") != string::npos) {
            weighted = (line.find("Да") != string::npos);
        }
        else if (line.find("Ориентированный граф:") != string::npos) {
            directed = (line.find("Да") != string::npos);
        }
        else if (line.find("Матрица смежности:") != string::npos) {

            int matrixStartLine = -1;

            for (size_t j = idx + 1; j < lines.size(); j++) {
                if (lines[j].empty()) continue;

                stringstream testSS(lines[j]);
                string testToken;
                int numbersFound = 0;

                while (testSS >> testToken) {
                    bool isNumber = true;
                    for (char c : testToken) {
                        if (!isdigit(c)) {
                            isNumber = false;
                            break;
                        }
                    }
                    if (isNumber) {
                        numbersFound++;
                    }
                }

                if (numbersFound >= vertices) {
                    for (size_t k = j + 1; k < lines.size(); k++) {
                        if (!lines[k].empty() && lines[k].find_first_not_of(' ') != string::npos) {
                            matrixStartLine = k;
                            break;
                        }
                    }
                    break;
                }
            }

            if (matrixStartLine == -1) {
                for (size_t j = idx + 1; j < lines.size(); j++) {
                    if (lines[j].empty()) continue;

                    stringstream testSS(lines[j]);
                    string testToken;
                    int valuesFound = 0;

                    while (testSS >> testToken) {
                        valuesFound++;
                    }

                    if (valuesFound == vertices + 1) { 
                        matrixStartLine = j;
                        break;
                    }
                }
            }

            if (matrixStartLine == -1) {
                cout << "Ошибка: не найдено начало матрицы в файле\n";
                return false;
            }

            if (vertices < 2 || vertices > 100) {
                cout << "Ошибка: неверное количество вершин (" << vertices << ")\n";
                return false;
            }

            graph = Graph(vertices, weighted, directed);

            int rowsRead = 0;
            for (int i = matrixStartLine; i < lines.size() && rowsRead < vertices; i++) {
                if (lines[i].empty()) continue;

                stringstream ss(lines[i]);
                string rowNum;

                if (!(ss >> rowNum)) {
                    cout << "Ошибка: пустая строка в матрице\n";
                    return false;
                }

                for (int j = 0; j < vertices; j++) {
                    string valueStr;
                    if (!(ss >> valueStr)) {
                        cout << "Ошибка: неполная строка в матрице (строка " << rowsRead
                            << ", ожидалось " << vertices << " значений)\n";
                        return false;
                    }

                    if (valueStr == "0") {
                        graph.setEdge(rowsRead, j, Graph::INF);
                    }
                    else {
                        try {
                            long long value = stoll(valueStr);
                            graph.setEdge(rowsRead, j, value);
                        }
                        catch (...) {
                            cout << "Ошибка: некорректное значение в матрице: '"
                                << valueStr << "'\n";
                            return false;
                        }
                    }
                }
                rowsRead++;
            }

            if (rowsRead != vertices) {
                cout << "Ошибка: в матрице недостаточно строк. Ожидалось "
                    << vertices << ", получено " << rowsRead << "\n";
                return false;
            }

            cout << "Граф успешно загружен из файла!\n";
            return true;
        }
    }

    cout << "Ошибка: не найден раздел матрицы смежности\n";
    return false;
}

string addTxtExtension(const string& filename) {
    if (filename.length() >= 4 && filename.substr(filename.length() - 4) == ".txt") {
        return filename;
    }
    return filename + ".txt";
}

bool saveGraphToFile(const Graph& graph) {
    string filename;
    cout << "Введите имя файла для сохранения: ";
    cin >> filename;
    filename = addTxtExtension(filename);
    cout << "Файл будет сохранен как: " << filename << endl;

    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка: не удалось создать файл " << filename << "\n";
        return false;
    }

    file << "=== ГРАФ ===\n";
    file << "Количество вершин: " << graph.getVertices() << "\n";
    file << "Взвешенный граф: " << (graph.isWeighted() ? "Да" : "Нет") << "\n";
    file << "Ориентированный граф: " << (graph.isDirected() ? "Да" : "Нет") << "\n\n";

    file << "Матрица смежности:\n";
    const auto& matrix = graph.getAdjacencyMatrix();

    file << "    ";
    for (int j = 0; j < graph.getVertices(); j++) {
        file << setw(4) << j;
    }
    file << "\n";

    for (int i = 0; i < graph.getVertices(); i++) {
        file << setw(4) << i;
        for (int j = 0; j < graph.getVertices(); j++) {
            if (matrix[i][j] == Graph::INF) {
                file << setw(4) << "0";
            }
            else {
                file << setw(4) << matrix[i][j];
            }
        }
        file << "\n";
    }

    file.close();
    cout << "Граф успешно сохранен в файл " << filename << "\n";
    return true;
}

string formatTimeMicroseconds(long long microseconds) {
    stringstream ss;
    if (microseconds < 1000) {
        ss << microseconds << " мкс";
    }
    else if (microseconds < 1000000) {
        ss << fixed << setprecision(2) << microseconds / 1000.0 << " мс";
    }
    else {
        ss << fixed << setprecision(2) << microseconds / 1000000.0 << " с";
    }
    return ss.str();
}

bool saveResults(const Graph& graph) {
    string filename;
    cout << "Введите имя файла для сохранения результатов: ";
    cin >> filename;

    filename = addTxtExtension(filename);
    cout << "Файл будет сохранен как: " << filename << endl;

    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка: не удалось создать файл " << filename << "\n";
        return false;
    }

    file << "=== РЕЗУЛЬТАТЫ АЛГОРИТМА ФЛОЙДА ===\n";
    file << "Количество вершин: " << graph.getVertices() << "\n";
    file << "Взвешенный граф: " << (graph.isWeighted() ? "Да" : "Нет") << "\n";
    file << "Ориентированный граф: " << (graph.isDirected() ? "Да" : "Нет") << "\n";

    if (graph.isFloydExecuted()) {
        file << "Время выполнения алгоритма: " << formatTimeMicroseconds(graph.getExecutionTime()) << "\n";
    }

    file << "\n";

    file << "Исходная матрица смежности:\n";
    const auto& matrix = graph.getAdjacencyMatrix();

    file << "    ";
    for (int j = 0; j < graph.getVertices(); j++) {
        file << setw(4) << j;
    }
    file << "\n";

    for (int i = 0; i < graph.getVertices(); i++) {
        file << setw(4) << i;
        for (int j = 0; j < graph.getVertices(); j++) {
            if (matrix[i][j] == Graph::INF) {
                file << setw(4) << "0";
            }
            else {
                file << setw(4) << matrix[i][j];
            }
        }
        file << "\n";
    }

    if (graph.isFloydExecuted()) {
        file << "\nМатрица кратчайших путей:\n";
        const auto& paths = graph.getShortestPaths();

        file << "    ";
        for (int j = 0; j < graph.getVertices(); j++) {
            file << setw(4) << j;
        }
        file << "\n";

        for (int i = 0; i < graph.getVertices(); i++) {
            file << setw(4) << i;
            for (int j = 0; j < graph.getVertices(); j++) {
                if (paths[i][j] == Graph::INF) {
                    file << setw(4) << "0";
                }
                else {
                    file << setw(4) << paths[i][j];
                }
            }
            file << "\n";
        }

        file << "\nКратчайшие расстояния:\n";
        for (int i = 0; i < graph.getVertices(); i++) {
            for (int j = 0; j < graph.getVertices(); j++) {
                if (i != j) {
                    long long distance = paths[i][j];
                    if (distance == Graph::INF) {
                        file << "Из " << i << " в " << j << ": нет\n";
                    }
                    else {
                        file << "Из " << i << " в " << j << ": " << distance << "\n";
                    }
                }
            }
        }
    }
    else {
        file << "\nАлгоритм Флойда еще не выполнен!\n";
    }

    file.close();
    cout << "Результаты успешно сохранены в файл " << filename << "\n";
    return true;
}