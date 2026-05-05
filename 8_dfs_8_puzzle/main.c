#include <stdio.h>

#define SIZE 9
#define MAX_DEPTH 30

int goal[] = {1, 2, 3, 8, 0, 4, 7, 6, 5};

int path[MAX_DEPTH + 1][SIZE];
int solutionDepth;

void copyState(int dest[SIZE], int src[SIZE])
{
    int i;
    for (i = 0; i < SIZE; i++)
    {
        dest[i] = src[i];
    }
}

int statesEqual(int a[SIZE], int b[SIZE])
{
    int i;
    for (i = 0; i < SIZE; i++)
    {
        if (a[i] != b[i])
        {
            return 0;
        }
    }
    return 1;
}

int getBlank(int s[SIZE])
{
    int i;
    for (i = 0; i < SIZE; i++)
    {
        if (s[i] == 0)
        {
            return i;
        }
    }
    return -1;
}

int isInPath(int s[SIZE], int depth)
{
    int i;
    for (i = 0; i <= depth; i++)
    {
        if (statesEqual(path[i], s))
        {
            return 1;
        }
    }
    return 0;
}

int dfs(int s[SIZE], int depth, int maxDepth)
{
    int i;
    int blank;
    int r;
    int c;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    copyState(path[depth], s);

    if (statesEqual(s, goal))
    {
        solutionDepth = depth;
        return 1;
    }

    if (depth == maxDepth)
    {
        return 0;
    }

    blank = getBlank(s);
    r = blank / 3;
    c = blank % 3;

    for (i = 0; i < 4; i++)
    {
        int nr;
        int nc;
        int nb;
        int next[SIZE];
        int t;

        nr = r + dr[i];
        nc = c + dc[i];
        if (nr < 0 || nr >= 3 || nc < 0 || nc >= 3)
        {
            continue;
        }

        nb = nr * 3 + nc;
        copyState(next, s);
        t = next[nb];
        next[nb] = next[blank];
        next[blank] = t;

        if (isInPath(next, depth) == 0)
        {
            if (dfs(next, depth + 1, maxDepth) == 1)
            {
                return 1;
            }
        }
    }

    return 0;
}

void printState(int s[SIZE])
{
    int i;
    for (i = 0; i < SIZE; i++)
    {
        if (i % 3 == 0)
        {
            printf("\n");
        }
        printf("%d ", s[i]);
    }
    printf("\n");
}

void readState(int s[SIZE])
{
    int i;
    for (i = 0; i < SIZE; i++)
    {
        scanf("%d", &s[i]);
    }
}

int main()
{
    int start[] = {2, 8, 3, 1, 6, 4, 7, 0, 5};
    int maxDepth;
    int i;

    // printf("Enter start state (9 numbers, 0 for blank): ");
    // readState(start);
    // printf("Enter goal state (9 numbers, 0 for blank): ");
    // readState(goal);
    printf("Enter max depth (<= 30): ");
    scanf("%d", &maxDepth);

    if (maxDepth > MAX_DEPTH)
    {
        maxDepth = MAX_DEPTH;
    }

    if (dfs(start, 0, maxDepth) == 1)
    {
        printf("Solution path:\n");
        for (i = 0; i <= solutionDepth; i++)
        {
            printf("Step %d:", i);
            printState(path[i]);
        }
    }
    else
    {
        printf("No solution within depth limit.\n");
    }

    return 0;
}