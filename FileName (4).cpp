#include <iostream>
#include <vector>
#include <queue>
#include <random>
#include <chrono>
#include <memory>
#include <string>
#include <limits>
#include <sstream>

using namespace std;

// Структуры данных из лабораторной работы №3
struct Node {
    int data;
    shared_ptr<Node> next;

    Node(int value = 0) : data(value), next(nullptr) {}
};

struct Queue {
    shared_ptr<Node> front;
    shared_ptr<Node> rear;
    size_t size;

    Queue() : front(nullptr), rear(nullptr), size(0) {}
};

// Функции для очереди
void queueEnqueue(Queue& q, int value) {
    auto newNode = make_shared<Node>(value);

    if (!q.rear) {
        q.front = q.rear = newNode;
    }
    else {
        q.rear->next = newNode;
        q.rear = newNode;
    }
    q.size++;
}

int queueDequeue(Queue& q) {
    if (!q.front) {
        throw runtime_error("Очередь пуста");
    }

    int value = q.front->data;
    q.front = q.front->next;

    if (!q.front) {
        q.rear = nullptr;
    }

    q.size--;
    return value;
}

bool queueIsEmpty(const Queue& q) {
    return q.front == nullptr;
}

void clearQueue(Queue& q) {
    q.front = nullptr;
    q.rear = nullptr;
    q.size = 0;
}

// Функция для ввода матрицы смежности с клавиатуры
vector<vector<int>> inputAdjacencyMatrix() {
    int n;
    cout << "Введите количество вершин графа: ";
    cin >> n;

    if (n <= 0) {
        throw invalid_argument("Количество вершин должно быть положительным числом");
    }

    vector<vector<int>> matrix(n, vector<int>(n, 0));

    cout << "\nВведите матрицу смежности " << n << "x" << n << ":\n";
    cout << "(Вводите строки через пробел, каждую строку с новой строки)\n\n";

    // Очистка буфера ввода
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < n; ++i) {
        string line;
        cout << "Строка " << i << ": ";
        getline(cin, line);

        stringstream ss(line);
        for (int j = 0; j < n; ++j) {
            if (!(ss >> matrix[i][j])) {
                throw invalid_argument("Ошибка ввода: неверный формат данных");
            }

            // Проверка на неориентированный граф
            if (matrix[i][j] != 0 && matrix[i][j] != 1) {
                throw invalid_argument("Матрица смежности должна содержать только 0 и 1");
            }
        }
    }

    // Проверка симметричности для неориентированного графа
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (matrix[i][j] != matrix[j][i]) {
                cout << "Предупреждение: матрица не симметрична. Граф будет считаться ориентированным.\n";
                return matrix;
            }
        }
    }

    return matrix;
}

// Функция для генерации случайной матрицы смежности
vector<vector<int>> generateAdjacencyMatrix(int n) {
    vector<vector<int>> matrix(n, vector<int>(n, 0));

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, 1);

    // Генерация неориентированного графа
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int edge = dis(gen); // 0 или 1
            matrix[i][j] = edge;
            matrix[j][i] = edge;
        }
    }

    return matrix;
}

// Функция для вывода матрицы смежности
void printMatrix(const vector<vector<int>>& matrix) {
    int n = matrix.size();
    cout << "Матрица смежности (" << n << "x" << n << "):\n";
    cout << "   ";
    for (int i = 0; i < n; ++i) {
        cout << i << " ";
    }
    cout << "\n";

    for (int i = 0; i < n; ++i) {
        cout << i << ": ";
        for (int j = 0; j < n; ++j) {
            cout << matrix[i][j] << " ";
        }
        cout << "\n";
    }
}

// Задание 1.1: Обход в ширину с использованием queue
vector<int> BFS_queue(const vector<vector<int>>& graph, int start) {
    int n = graph.size();
    vector<bool> visited(n, false);
    vector<int> traversal_order;
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int current = q.front();
        q.pop();
        traversal_order.push_back(current);

        for (int i = 0; i < n; ++i) {
            if (graph[current][i] == 1 && !visited[i]) {
                visited[i] = true;
                q.push(i);
            }
        }
    }

    return traversal_order;
}

// Задание 1.2: Обход в ширину с использованием списков смежности
vector<vector<int>> convertToAdjacencyList(const vector<vector<int>>& matrix) {
    int n = matrix.size();
    vector<vector<int>> adj_list(n);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (matrix[i][j] == 1) {
                adj_list[i].push_back(j);
            }
        }
    }

    return adj_list;
}

vector<int> BFS_adjacency_list(const vector<vector<int>>& adj_list, int start) {
    int n = adj_list.size();
    vector<bool> visited(n, false);
    vector<int> traversal_order;
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int current = q.front();
        q.pop();
        traversal_order.push_back(current);

        for (int neighbor : adj_list[current]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }

    return traversal_order;
}

// Задание 2: Обход в ширину с использованием собственной очереди
vector<int> BFS_custom_queue(const vector<vector<int>>& graph, int start) {
    int n = graph.size();
    vector<bool> visited(n, false);
    vector<int> traversal_order;
    Queue q;

    visited[start] = true;
    queueEnqueue(q, start);

    while (!queueIsEmpty(q)) {
        int current = queueDequeue(q);
        traversal_order.push_back(current);

        for (int i = 0; i < n; ++i) {
            if (graph[current][i] == 1 && !visited[i]) {
                visited[i] = true;
                queueEnqueue(q, i);
            }
        }
    }

    return traversal_order;
}

// Обход в ширину с использованием собственной очереди для списков смежности
vector<int> BFS_custom_queue_adj_list(const vector<vector<int>>& adj_list, int start) {
    int n = adj_list.size();
    vector<bool> visited(n, false);
    vector<int> traversal_order;
    Queue q;

    visited[start] = true;
    queueEnqueue(q, start);

    while (!queueIsEmpty(q)) {
        int current = queueDequeue(q);
        traversal_order.push_back(current);

        for (int neighbor : adj_list[current]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                queueEnqueue(q, neighbor);
            }
        }
    }

    return traversal_order;
}

// Функция для измерения времени выполнения
template<typename Func, typename... Args>
double measureTime(Func func, Args&&... args) {
    auto start = chrono::high_resolution_clock::now();
    func(forward<Args>(args)...);
    auto end = chrono::high_resolution_clock::now();
    return chrono::duration<double, milli>(end - start).count();
}

// Меню выбора способа ввода матрицы
vector<vector<int>> selectMatrixInput() {
    cout << "\n=== ВЫБОР СПОСОБА ВВОДА МАТРИЦЫ ===\n";
    cout << "1. Ввести матрицу вручную\n";
    cout << "2. Сгенерировать случайную матрицу\n";
    cout << "Выберите вариант: ";

    int choice;
    cin >> choice;

    if (choice == 1) {
        return inputAdjacencyMatrix();
    }
    else if (choice == 2) {
        int n;
        cout << "Введите количество вершин: ";
        cin >> n;
        return generateAdjacencyMatrix(n);
    }
    else {
        throw invalid_argument("Неверный выбор");
    }
}

int main() {
    system("chcp 1251");

    try {
        // Выбор способа ввода матрицы
        auto matrix = selectMatrixInput();
        printMatrix(matrix);

        // Выбор начальной вершины
        int start_vertex;
        cout << "\nВведите начальную вершину для обхода (0-" << matrix.size() - 1 << "): ";
        cin >> start_vertex;

        if (start_vertex < 0 || start_vertex >= matrix.size()) {
            throw invalid_argument("Неверный номер начальной вершины");
        }

        // Задание 1
        cout << "\n=== ЗАДАНИЕ 1 ===\n";

        // Обход в ширину с queue
        cout << "\n1. Обход в ширину с использованием queue:\n";
        auto result1 = BFS_queue(matrix, start_vertex);
        cout << "Порядок обхода: ";
        for (int vertex : result1) {
            cout << vertex << " ";
        }
        cout << "\n";

        // Обход в ширину для списков смежности
        cout << "\n2. Обход в ширину для списков смежности:\n";
        auto adj_list = convertToAdjacencyList(matrix);
        auto result2 = BFS_adjacency_list(adj_list, start_vertex);
        cout << "Порядок обхода: ";
        for (int vertex : result2) {
            cout << vertex << " ";
        }
        cout << "\n";

        // Вывод списков смежности
        cout << "\nСписки смежности:\n";
        for (size_t i = 0; i < adj_list.size(); ++i) {
            cout << i << ": ";
            for (int neighbor : adj_list[i]) {
                cout << neighbor << " ";
            }
            cout << "\n";
        }

        // Задание 2
        cout << "\n=== ЗАДАНИЕ 2 ===\n";

        // Обход в ширину с собственной очередью
        cout << "1. Обход в ширину с использованием собственной очереди:\n";
        auto result3 = BFS_custom_queue(matrix, start_vertex);
        cout << "Порядок обхода: ";
        for (int vertex : result3) {
            cout << vertex << " ";
        }
        cout << "\n";

        // Сравнение времени выполнения
        cout << "\n2. Сравнение времени выполнения:\n";

        // Измерение времени для текущего графа
        double time_queue = measureTime([&]() {
            BFS_queue(matrix, start_vertex);
            });

        double time_adj_list = measureTime([&]() {
            BFS_adjacency_list(adj_list, start_vertex);
            });

        double time_custom = measureTime([&]() {
            BFS_custom_queue(matrix, start_vertex);
            });

        double time_custom_adj_list = measureTime([&]() {
            BFS_custom_queue_adj_list(adj_list, start_vertex);
            });

        cout << "Время queue (матрица): " << time_queue << " мс\n";
        cout << "Время queue (список смежности): " << time_adj_list << " мс\n";
        cout << "Время custom queue (матрица): " << time_custom << " мс\n";
        cout << "Время custom queue (список смежности): " << time_custom_adj_list << " мс\n";

        cout << "\nОтношения времени выполнения:\n";
        cout << "Список смежности / Матрица (queue): " << (time_adj_list / time_queue) << "\n";
        cout << "Custom queue / queue (матрица): " << (time_custom / time_queue) << "\n";
        cout << "Custom queue / queue (список смежности): " << (time_custom_adj_list / time_adj_list) << "\n";

        // Дополнительное сравнение для больших графов
        char choice;
        cout << "\nХотите выполнить сравнение для больших графов? (y/n): ";
        cin >> choice;

        if (choice == 'y' || choice == 'Y') {
            cout << "\nСравнение времени выполнения для графов разных размеров:\n";

            vector<int> sizes = { 100, 500, 1000 };
            int iterations = 3;

            for (int size : sizes) {
                cout << "\nРазмер графа: " << size << "x" << size << "\n";

                double total_time_queue_matrix = 0;
                double total_time_queue_adj_list = 0;
                double total_time_custom_matrix = 0;
                double total_time_custom_adj_list = 0;

                for (int i = 0; i < iterations; ++i) {
                    auto test_matrix = generateAdjacencyMatrix(size);
                    auto test_adj_list = convertToAdjacencyList(test_matrix);

                    // Измерение времени для queue с матрицей
                    total_time_queue_matrix += measureTime([&]() {
                        BFS_queue(test_matrix, 0);
                        });

                    // Измерение времени для queue со списком смежности
                    total_time_queue_adj_list += measureTime([&]() {
                        BFS_adjacency_list(test_adj_list, 0);
                        });

                    // Измерение времени для custom queue с матрицей
                    total_time_custom_matrix += measureTime([&]() {
                        BFS_custom_queue(test_matrix, 0);
                        });

                    // Измерение времени для custom queue со списком смежности
                    total_time_custom_adj_list += measureTime([&]() {
                        BFS_custom_queue_adj_list(test_adj_list, 0);
                        });
                }

                double avg_time_queue_matrix = total_time_queue_matrix / iterations;
                double avg_time_queue_adj_list = total_time_queue_adj_list / iterations;
                double avg_time_custom_matrix = total_time_custom_matrix / iterations;
                double avg_time_custom_adj_list = total_time_custom_adj_list / iterations;

                cout << "Среднее время queue (матрица): " << avg_time_queue_matrix << " мс\n";
                cout << "Среднее время queue (список смежности): " << avg_time_queue_adj_list << " мс\n";
                cout << "Среднее время custom queue (матрица): " << avg_time_custom_matrix << " мс\n";
                cout << "Среднее время custom queue (список смежности): " << avg_time_custom_adj_list << " мс\n";

                cout << "\nОтношения времени выполнения:\n";
                cout << "Список смежности / Матрица (queue): " << (avg_time_queue_adj_list / avg_time_queue_matrix) << "\n";
                cout << "Custom queue / queue (матрица): " << (avg_time_custom_matrix / avg_time_queue_matrix) << "\n";
                cout << "Custom queue / queue (список смежности): " << (avg_time_custom_adj_list / avg_time_queue_adj_list) << "\n";
            }
        }

    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}