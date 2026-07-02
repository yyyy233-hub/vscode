#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_VERTEX 20

typedef struct {
    int vertexNum;
    int edges[MAX_VERTEX][MAX_VERTEX];
} Graph;

void initGraph(Graph *g, int n) {
    g->vertexNum = n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            g->edges[i][j] = 0;
}


void fillGraphFromID(Graph *g, const char *id) {
    int n = g->vertexNum;
    int len = strlen(id);
    int idx = 0;

    for (int i = 0; i < n && idx < len; i++) {
        for (int j = i + 1; j < n && idx < len; j++) {
            int val = id[idx] - '0';   
            g->edges[i][j] = val;
            g->edges[j][i] = val;    
            idx++;
        }
    }
}

void printMatrix(Graph *g) {
    printf("邻接矩阵：\n");
    for (int i = 0; i < g->vertexNum; i++) {
        for (int j = 0; j < g->vertexNum; j++) {
            printf("%d ", g->edges[i][j]);
        }
        printf("\n");
    }
}

void DFS(Graph *g, int v, bool visited[]) {
    visited[v] = true;
    printf("%d ", v);
    for (int i = 0; i < g->vertexNum; i++) {
        if (g->edges[v][i] != 0 && !visited[i]) {  
            DFS(g, i, visited);
        }
    }
}

void BFS(Graph *g, int start) {
    bool visited[MAX_VERTEX] = {false};
    int queue[MAX_VERTEX];
    int front = 0, rear = 0;

    visited[start] = true;
    queue[rear++] = start;

    while (front != rear) {
        int v = queue[front++];
        printf("%d ", v);
        for (int i = 0; i < g->vertexNum; i++) {
            if (g->edges[v][i] != 0 && !visited[i]) {
                visited[i] = true;
                queue[rear++] = i;
            }
        }
    }
}

int main() {
    Graph g;
    initGraph(&g, 6);              
    fillGraphFromID(&g, "3123040133"); 

    printMatrix(&g);

    printf("\n深度优先遍历（从顶点0开始）：\n");
    bool visited[MAX_VERTEX] = {false};
    DFS(&g, 0, visited);
    printf("\n");

    printf("广度优先遍历（从顶点0开始）：\n");
    BFS(&g, 0);
    printf("\n");

    return 0;
}
