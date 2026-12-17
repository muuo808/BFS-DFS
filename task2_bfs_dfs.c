/*
 * Task 2: Program to implement BFS and DFS in C
 *
 * The graph is undirected and stored as an adjacency matrix.
 *   - BFS uses a queue (array based)
 *   - DFS uses recursion (the call stack acts as the stack)
 *
 * Compile:  gcc task2_bfs_dfs.c -o bfs_dfs
 * Run:      ./bfs_dfs
 */

#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];   /* adjacency matrix */
int n;               /* number of vertices */

/* ---------------------------- BFS ---------------------------- */
void bfs(int start)
{
    int visited[MAX] = {0};
    int queue[MAX];
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;               /* enqueue start */

    printf("BFS traversal: ");
    while (front < rear) {               /* while queue is not empty */
        int v = queue[front++];          /* dequeue */
        printf("%d ", v);

        for (int w = 0; w < n; w++) {
            if (adj[v][w] && !visited[w]) {
                visited[w] = 1;          /* mark when enqueued */
                queue[rear++] = w;
            }
        }
    }
    printf("\n");
}

/* ---------------------------- DFS ---------------------------- */
void dfs_visit(int v, int visited[])
{
    visited[v] = 1;
    printf("%d ", v);

    for (int w = 0; w < n; w++) {
        if (adj[v][w] && !visited[w])
            dfs_visit(w, visited);       /* go deeper */
    }
}

void dfs(int start)
{
    int visited[MAX] = {0};

    printf("DFS traversal: ");
    dfs_visit(start, visited);
    printf("\n");
}

/* ---------------------------- main ---------------------------- */
int main(void)
{
    int edges, u, v, start;

    printf("Enter number of vertices (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter number of edges: ");
    if (scanf("%d", &edges) != 1 || edges < 0) {
        printf("Invalid number of edges.\n");
        return 1;
    }

    printf("Enter each edge as two vertices (0 to %d), e.g. 0 1:\n", n - 1);
    for (int i = 0; i < edges; i++) {
        if (scanf("%d %d", &u, &v) != 2 ||
            u < 0 || u >= n || v < 0 || v >= n) {
            printf("Invalid edge.\n");
            return 1;
        }
        adj[u][v] = 1;
        adj[v][u] = 1;                   /* undirected graph */
    }

    printf("Enter starting vertex: ");
    if (scanf("%d", &start) != 1 || start < 0 || start >= n) {
        printf("Invalid starting vertex.\n");
        return 1;
    }

    printf("\nAdjacency matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", adj[i][j]);
        printf("\n");
    }
    printf("\n");

    bfs(start);
    dfs(start);

    return 0;
}
