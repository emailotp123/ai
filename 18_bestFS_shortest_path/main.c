#include <stdio.h>

#define MAXN 20

int adj[MAXN][MAXN];
int h[MAXN];
int parent[MAXN];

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
    int visited[MAXN];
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
        visited[i] = 0;
        parent[i] = -1;
    }

    openCount = 0;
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
            if (h[open[i]] < h[open[bestPos]])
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

        visited[current] = 1;
        for (i = 0; i < n; i++)
        {
            if (adj[current][i] > 0 && visited[i] == 0)
            {
                if (inOpen(open, openCount, i) == 0)
                {
                    parent[i] = current;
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
        int cost;

        len = 0;
        i = goal;
        while (i != -1)
        {
            path[len] = i;
            len++;
            i = parent[i];
        }

        cost = 0;
        for (i = len - 1; i > 0; i--)
        {
            cost += adj[path[i]][path[i - 1]];
        }

        printf("Best-first path:\n");
        for (i = len - 1; i >= 0; i--)
        {
            printf("%d ", path[i]);
        }
        printf("\nPath cost (by weights): %d\n", cost);
    }
    else
    {
        printf("No path found.\n");
    }

    return 0;
}
