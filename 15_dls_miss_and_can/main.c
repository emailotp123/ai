#include <stdio.h>

#define DEPTH_LIMIT 3

typedef struct
{
    int m;
    int c;
    int b;
} State;

State path[DEPTH_LIMIT + 1];
int solutionDepth;

int isValid(int m, int c)
{
    if (m < 0 || m > 3 || c < 0 || c > 3)
    {
        return 0;
    }
    if (m > 0 && m < c)
    {
        return 0;
    }
    if ((3 - m) > 0 && (3 - m) < (3 - c))
    {
        return 0;
    }
    return 1;
}

int isInPath(State s, int depth)
{
    int i;
    for (i = 0; i <= depth; i++)
    {
        if (path[i].m == s.m && path[i].c == s.c && path[i].b == s.b)
        {
            return 1;
        }
    }
    return 0;
}

int dls(State s, int depth)
{
    int dm[5] = {1, 2, 0, 0, 1};
    int dc[5] = {0, 0, 1, 2, 1};
    int i;

    path[depth] = s;

    if (s.m == 0 && s.c == 0 && s.b == 1)
    {
        solutionDepth = depth;
        return 1;
    }

    if (depth == DEPTH_LIMIT)
    {
        return 0;
    }

    for (i = 0; i < 5; i++)
    {
        State next;

        if (s.b == 0)
        {
            next.m = s.m - dm[i];
            next.c = s.c - dc[i];
            next.b = 1;
        }
        else
        {
            next.m = s.m + dm[i];
            next.c = s.c + dc[i];
            next.b = 0;
        }

        if (isValid(next.m, next.c) == 0)
        {
            continue;
        }
        if (isInPath(next, depth) == 1)
        {
            continue;
        }
        if (dls(next, depth + 1) == 1)
        {
            return 1;
        }
    }

    return 0;
}

int main()
{
    State start;
    int i;

    start.m = 3;
    start.c = 3;
    start.b = 0;

    if (dls(start, 0) == 1)
    {
        printf("Solution within depth %d:\n", DEPTH_LIMIT);
        for (i = 0; i <= solutionDepth; i++)
        {
            printf("Step %d: (%d,%d) Boat:%s\n", i, path[i].m, path[i].c,
                   path[i].b == 0 ? "L" : "R");
        }
    }
    else
    {
        printf("No solution within depth limit %d.\n", DEPTH_LIMIT);
    }

    return 0;
}
