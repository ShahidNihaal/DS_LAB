#include <stdio.h>
#define MAX 10

int adj[MAX][MAX], visited[MAX];

void dfs(int v, int n) {
    visited[v] = 1;
    for (int i = 0; i < n; i++) {
        if (adj[v][i] && !visited[i])
            dfs(i, n);
    }
}

int main() {
    int n = 4, connected = 1;
    int mat[4][4] = {
        {0,1,0,0},
        {1,0,1,0},
        {0,1,0,1},
        {0,0,1,0}
    };
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            adj[i][j] = mat[i][j];
    dfs(0, n);
    for (int i = 0; i < n; i++) {
        if (!visited[i]) { connected = 0; break; }
    }
    if (connected)
        printf("The graph is connected.\n");
    else
        printf("The graph is not connected.\n");
    return 0;
}
