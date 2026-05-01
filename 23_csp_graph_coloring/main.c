#include <stdio.h>

#define MAXN 10

int adj[MAXN][MAXN];
int color[MAXN];
int n;
int m;

int isSafe(int v, int c)
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (adj[v][i] == 1 && color[i] == c)
        {
            return 0;
        }
    }
    return 1;
}

int solve(int v)
{
    int c;
    if (v == n)
    {
        return 1;
    }
    for (c = 1; c <= m; c++)
    {
        if (isSafe(v, c) == 1)
        {
            color[v] = c;
            if (solve(v + 1) == 1)
            {
                return 1;
            }
            color[v] = 0;
        }
    }
    return 0;
}

int main()
{
    int i;
    int j;

    printf("Enter number of vertices (<= 10): ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (0/1):\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            scanf("%d", &adj[i][j]);
        }
    }

    printf("Enter number of colors: ");
    scanf("%d", &m);

    for (i = 0; i < n; i++)
    {
        color[i] = 0;
    }

    if (solve(0) == 1)
    {
        printf("Coloring:\n");
        for (i = 0; i < n; i++)
        {
            printf("Vertex %d -> Color %d\n", i, color[i]);
        }
    }
    else
    {
        printf("No coloring possible with %d colors.\n", m);
    }

    return 0;
}
