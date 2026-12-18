#include <stdio.h>
#define MAX 10

int adj[MAX][MAX], visited[MAX], queue[MAX], front = 0, rear = 0;

void bfs(int n, int start) {
    visited[start] = 1;
    queue[rear++] = start;
    printf("BFS Traversal: ");
    while (front < rear) {
        int v = queue[front++];
        printf("%d ", v);
        for (int i = 0; i < n; i++) {
            if (adj[v][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    printf("\n");
}

int main() {
    int n = 5;
    int mat[5][5] = {
        {0,1,1,0,0},
        {1,0,0,1,0},
        {1,0,0,1,1},
        {0,1,1,0,0},
        {0,0,1,0,0}
    };
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            adj[i][j] = mat[i][j];
    bfs(n, 0);
    return 0;
}
