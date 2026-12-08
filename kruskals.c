#include <stdio.h>
#include <limits.h>

int main()
{
    int n;

    printf("Enter the Number of Vertices: ");
    scanf("%d", &n);

    int adj[n][n], parent[n], cost = 0;

    printf("Enter the Cost Adjacency Matrix (Enter 0 for no edge):\n");

    for (int i = 0; i < n; i++)
    {
        parent[i] = i;

        for (int j = 0; j < n; j++)
        {
            scanf("%d", &adj[i][j]);

            if (adj[i][j] == 0)
                adj[i][j] = INT_MAX;
        }
    }

    int e = 0;

    printf("SPANNING TREE: EDGES ARE\n");

    while (e < n - 1)
    {
        int min = INT_MAX, u = -1, v = -1;

        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                if (adj[i][j] < min)
                {
                    min = adj[i][j];
                    u = i;
                    v = j;
                }
            }
        }

        if (min == INT_MAX)
        {
            printf("Graph is disconnected. No MST possible.\n");
            return 0;
        }

        adj[u][v] = adj[v][u] = INT_MAX;

        int a = u, b = v;

        while (parent[a] != a)
            a = parent[a];

        while (parent[b] != b)
            b = parent[b];

        if (a != b)
        {
            parent[b] = a;
            cost += min;

            printf("{%d, %d} = %d\n", u, v, min);

            e++;
        }
    }

    printf("Total Cost = %d\n", cost);

    return 0;
}
