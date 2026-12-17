#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

class Graph {
private:
    int V;                      // Количество вершин
    vector<vector<int>> adj;    // Список смежности

    // Вспомогательный рекурсивный DFS
    void dfsUtil(int v, vector<bool>& visited) const {
        visited[v] = true;
        cout << v << " ";

        for (int u : adj[v]) {
            if (!visited[u]) {
                dfsUtil(u, visited);
            }
        }
    }

public:
    Graph(int vertices) : V(vertices), adj(vertices) {}

    // Добавление ребра
    void addEdge(int u, int v) {
        if (u < 0 || u >= V || v < 0 || v >= V) return;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Вывод списка смежности
    void printGraph() const {
        for (int i = 0; i < V; ++i) {
            cout << i << ": ";
            for (int u : adj[i]) {
                cout << u << " ";
            }
            cout << "\n";
        }
    }

    // Поиск в глубину (DFS)
    void DFS(int start) const {
        if (start < 0 || start >= V) return;
        vector<bool> visited(V, false);
        cout << "DFS (с вершины " << start << "): ";
        dfsUtil(start, visited);
        cout << "\n";
    }

    // Поиск в ширину (BFS)
    void BFS(int start) const {
        if (start < 0 || start >= V) return;
        vector<bool> visited(V, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        cout << "BFS (с вершины " << start << "): ";
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            cout << v << " ";
            for (int u : adj[v]) {
                if (!visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
            }
        }
        cout << "\n";
    }

    bool hasPath(int start, int end) const {
        if (start < 0 || start >= V || end < 0 || end >= V) return false;
        if (start == end) return true;
        vector<bool> visited(V, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int u : adj[v]) {
                if (u == end) return true;
                if (!visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
            }
        }
        return false;
    }

    // Вывод всех компонент связности
    void printConnectedComponents() const {
        vector<bool> visited(V, false);
        int compNum = 1;

        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                cout << "Компонента " << compNum++ << ": ";
                queue<int> q;
                visited[i] = true;
                q.push(i);

                while (!q.empty()) {
                    int v = q.front();
                    q.pop();
                    cout << v << " ";

                    for (int u : adj[v]) {
                        if (!visited[u]) {
                            visited[u] = true;
                            q.push(u);
                        }
                    }
                }
                cout << "\n";
            }
        }
    }

  
};

int main() {
    setlocale(LC_ALL, "ru");
    Graph g(7);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(4, 5);
    g.addEdge(5, 6);

    cout << "Список смежности\n";
    g.printGraph();

    cout << "\nОбходы\n";
    g.DFS(0);
    g.BFS(0);

    cout << "\nПроверка наличия пути\n";
    cout << "Путь 0 -> 3: " << (g.hasPath(0, 3) ? "есть" : "нет") << "\n";
    cout << "Путь 0 -> 6: " << (g.hasPath(0, 6) ? "есть" : "нет") << "\n";

    cout << "\nКомпоненты связности\n";
    g.printConnectedComponents();
    return 0;
}