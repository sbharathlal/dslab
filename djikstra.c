#include <stdio.h>
#include <limits.h>

void printPath(int parent[], int v) {
    if (parent[v] == -1) {
        printf("%d", v);
        return;
    }
    printPath(parent, parent[v]);
    printf(" -> %d", v);
}

int main() {
    int n, src;
    printf("Enter the Number of Vertices: ");
    scanf("%d", &n);

    int adj[n][n], dist[n], vist[n], parent[n];

    printf("Enter the Cost Adjacency Matrix (Enter 0 for no edge):\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }

    printf("Enter the source vertex: ");
    scanf("%d", &src);

    if (src < 0 || src >= n) {
        printf("Invalid source vertex.\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        vist[i] = 0;
        parent[i] = -1;
    }

    dist[src] = 0;

    for (int count = 0; count < n - 1; count++) {
        int min = INT_MAX, u = -1;

        for (int i = 0; i < n; i++) {
            if (vist[i] == 0 && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        vist[u] = 1;

        for (int v = 0; v < n; v++) {
            if (vist[v] == 0 && adj[u][v] != 0 &&
                dist[u] + adj[u][v] < dist[v]) {
                dist[v] = dist[u] + adj[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\nVertex\tDistance\tPath\n");

    for (int i = 0; i < n; i++) {
        printf("%d\t", i);

        if (dist[i] == INT_MAX) {
            printf("INF\t\tNo path\n");
        } else {
            printf("%d\t\t", dist[i]);
            printPath(parent, i);
            printf("\n");
        }
    }

    return 0;
}
