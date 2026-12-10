#include <stdio.h>

#define MAX 100

int graph[MAX][MAX];
int backupGraph[MAX][MAX];
int numVertices;

void addEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
    backupGraph[u][v] = 1;
    backupGraph[v][u] = 1;
}

void restoreGraph() {
    for (int i = 0; i < numVertices; i++) {
        for (int j = 0; j < numVertices; j++) {
            graph[i][j] = backupGraph[i][j];
        }
    }
}

// 1. Алгоритм Хирхольцера
void hierholzerAlgorithm() {
    int stack[MAX * MAX];
    int path[MAX * MAX];
    int top = 0;
    int pathSize = 0;
    stack[top] = 0;

    while (top >= 0) {
        int current = stack[top];
        int nextVertex = -1;

        for (int i = 0; i < numVertices; i++) {
            if (graph[current][i] == 1) {
                nextVertex = i;
            }
        }

        if (nextVertex != -1) {
            graph[current][nextVertex] = 0;
            graph[nextVertex][current] = 0;
            top++;
            stack[top] = nextVertex;
        }
        else {
            path[pathSize] = current;
            pathSize++;
            top--;
        }
    }

    printf("Hierholzer: ");
    for (int i = pathSize - 1; i >= 0; i--) {
        printf("%d ", path[i]);
    }
    printf("\n");
}

// 2. Вспомогательная функция для Флёри
void dfs(int v, int visited[]) {
    visited[v] = 1;
    for (int i = 0; i < numVertices; i++) {
        if (graph[v][i] == 1 && visited[i] == 0) {
            dfs(i, visited);
        }
    }
}

// Проверка, является ли ребро мостом
int isBridge(int u, int v) {
    int visited[MAX] = { 0 };
    dfs(u, visited);
    int count1 = 0;
    for (int i = 0; i < numVertices; i++) {
        if (visited[i] == 1) count1++;
    }

    graph[u][v] = 0;
    graph[v][u] = 0;

    int visited2[MAX] = { 0 };
    dfs(u, visited2);
    int count2 = 0;
    for (int i = 0; i < numVertices; i++) {
        if (visited2[i] == 1) count2++;
    }

    graph[u][v] = 1;
    graph[v][u] = 1;

    if (count1 > count2) {
        return 1;
    }
    else {
        return 0;
    }
}

// 3. Алгоритм Флёри
void fleuryAlgorithm() {
    int current = 0;
    printf("Fleury: %d ", current);
    int edgesLeft = 1;

    while (edgesLeft > 0) {
        int nextVertex = -1;
        int foundNonBridge = 0;

        for (int i = 0; i < numVertices; i++) {
            if (graph[current][i] == 1 && foundNonBridge == 0) {
                if (isBridge(current, i) == 0) {
                    nextVertex = i;
                    foundNonBridge = 1;
                }
            }
        }

        if (foundNonBridge == 0) {
            for (int i = 0; i < numVertices; i++) {
                if (graph[current][i] == 1 && nextVertex == -1) {
                    nextVertex = i;
                }
            }
        }

        if (nextVertex != -1) {
            graph[current][nextVertex] = 0;
            graph[nextVertex][current] = 0;
            current = nextVertex;
            printf("%d ", current);
        }

        edgesLeft = 0;
        for (int i = 0; i < numVertices; i++) {
            for (int j = 0; j < numVertices; j++) {
                if (graph[i][j] == 1) {
                    edgesLeft++;
                }
            }
        }
        edgesLeft = edgesLeft / 2;
    }
    printf("\n");
}

// 4. Алгоритм поиска в глубину (DFS)
void dfsAlgorithm(int u) {
    for (int v = 0; v < numVertices; v++) {
        if (graph[u][v] == 1) {
            graph[u][v] = 0;
            graph[v][u] = 0;
            dfsAlgorithm(v);
        }
    }
    printf("%d ", u);
}

int main() {
    int numEdges, u, v;

    printf("Enter number of vertices: ");
    scanf_s("%d", &numVertices);

    for (int i = 0; i < numVertices; i++) {
        for (int j = 0; j < numVertices; j++) {
            graph[i][j] = 0;
            backupGraph[i][j] = 0;
        }
    }

    printf("Enter number of edges: ");
    scanf_s("%d", &numEdges);

    printf("Enter edges (e.g., 0 1):\n");
    for (int i = 0; i < numEdges; i++) {
        scanf_s("%d %d", &u, &v);
        addEdge(u, v);
    }

    printf("\n--- 1. Algorithm Hierholzer ---\n");
    hierholzerAlgorithm();

    restoreGraph();
    printf("\n--- 2. Algorithm Fleury ---\n");
    fleuryAlgorithm();

    restoreGraph();
    printf("\n--- 3. Algorithm DFS (Recursive) ---\n");
    dfsAlgorithm(0);
    printf("\n");

    return 0;
}
