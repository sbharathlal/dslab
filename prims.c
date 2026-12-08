#include <stdio.h>
#include <limits.h>

int main()
{
    int n;

    printf("Enter the Number of Vertices: ");
    scanf("%d", &n);

    int adj[n][n], vist[n], cost = 0;

    printf("Enter the Cost Adjacency Matrix (Enter 0 for no edge):\n");

    for (int i = 0; i < n; i++)
    {
        vist[i] = 0;

        for (int j = 0; j < n; j++)
        {
            scanf("%d", &adj[i][j]);

            if (adj[i][j] == 0)
                adj[i][j] = INT_MAX;
        }
    }

    int start;

    printf("Enter the starting vertex (0 to %d): ", n - 1);
    scanf("%d", &start);

    vist[start] = 1;

    int e = 0;

    printf("SPANNING TREE: EDGES ARE\n");

    while (e < n - 1)
    {
        int min = INT_MAX, u = -1, v = -1;

        for (int i = 0; i < n; i++)
        {
            if (vist[i] == 1)
            {
                for (int j = 0; j < n; j++)
                {
                    if (adj[i][j] < min && vist[j] == 0)
                    {
                        min = adj[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }

        if (min == INT_MAX)
        {
            printf("Graph is disconnected. No MST possible.\n");
            return 0;
        }

        cost += min;
        vist[v] = 1;

        printf("{%d, %d} = %d\n", u, v, min);

        e++;
    }

    printf("Total Cost = %d\n", cost);

    return 0;
}
