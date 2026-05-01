#include <stdio.h>

#define MAXN 20
#define INF 1000000

int adj[MAXN][MAXN];
int h[MAXN];
int g[MAXN];
int parent[MAXN];
int closed[MAXN];

int inOpen(int open[MAXN], int openCount, int node)
{
    int i;
    for (i = 0; i < openCount; i++)
    {
        if (open[i] == node)
        {
            return 1;
        }
    }
    return 0;
}

int main()
{
    int n;
    int i;
    int j;
    int start;
    int goal;
    int open[MAXN];
    int openCount;
    int found;

    printf("Enter number of nodes (<= 20): ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (0 no edge, weight otherwise):\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            scanf("%d", &adj[i][j]);
        }
    }

    printf("Enter heuristic values for nodes (0..n-1):\n");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &h[i]);
    }

    printf("Enter start and goal nodes: ");
    scanf("%d %d", &start, &goal);

    for (i = 0; i < n; i++)
    {
        g[i] = INF;
        parent[i] = -1;
        closed[i] = 0;
    }

    openCount = 0;
    g[start] = 0;
    open[openCount] = start;
    openCount++;

    found = 0;
    while (openCount > 0)
    {
        int bestPos;
        int current;

        bestPos = 0;
        for (i = 1; i < openCount; i++)
        {
            int f1;
            int f2;
            f1 = g[open[i]] + h[open[i]];
            f2 = g[open[bestPos]] + h[open[bestPos]];
            if (f1 < f2)
            {
                bestPos = i;
            }
        }

        current = open[bestPos];
        open[bestPos] = open[openCount - 1];
        openCount--;

        if (current == goal)
        {
            found = 1;
            break;
        }

        closed[current] = 1;
        for (i = 0; i < n; i++)
        {
            int w;
            int tempG;

            w = adj[current][i];
            if (w <= 0)
            {
                continue;
            }
            if (closed[i] == 1)
            {
                continue;
            }

            tempG = g[current] + w;
            if (tempG < g[i])
            {
                g[i] = tempG;
                parent[i] = current;
                if (inOpen(open, openCount, i) == 0)
                {
                    open[openCount] = i;
                    openCount++;
                }
            }
        }
    }

    if (found == 1)
    {
        int path[MAXN];
        int len;

        len = 0;
        i = goal;
        while (i != -1)
        {
            path[len] = i;
            len++;
            i = parent[i];
        }

        printf("A* path:\n");
        for (i = len - 1; i >= 0; i--)
        {
            printf("%d ", path[i]);
        }
        printf("\nPath cost: %d\n", g[goal]);
    }
    else
    {
        printf("No path found.\n");
    }

    return 0;
}
