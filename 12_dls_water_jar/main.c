#include <stdio.h>

#define DEPTH_LIMIT 3

int capA;
int capB;
int goal;
int pathA[DEPTH_LIMIT + 1];
int pathB[DEPTH_LIMIT + 1];
int solutionDepth;

int isInPath(int a, int b, int depth)
{
    int i;
    for (i = 0; i <= depth; i++)
    {
        if (pathA[i] == a && pathB[i] == b)
        {
            return 1;
        }
    }
    return 0;
}

int dls(int a, int b, int depth)
{
    int na;
    int nb;

    pathA[depth] = a;
    pathB[depth] = b;

    if (a == goal || b == goal)
    {
        solutionDepth = depth;
        return 1;
    }

    if (depth == DEPTH_LIMIT)
    {
        return 0;
    }

    na = capA;
    nb = b;
    if (isInPath(na, nb, depth) == 0)
    {
        if (dls(na, nb, depth + 1) == 1)
        {
            return 1;
        }
    }

    na = a;
    nb = capB;
    if (isInPath(na, nb, depth) == 0)
    {
        if (dls(na, nb, depth + 1) == 1)
        {
            return 1;
        }
    }

    na = 0;
    nb = b;
    if (isInPath(na, nb, depth) == 0)
    {
        if (dls(na, nb, depth + 1) == 1)
        {
            return 1;
        }
    }

    na = a;
    nb = 0;
    if (isInPath(na, nb, depth) == 0)
    {
        if (dls(na, nb, depth + 1) == 1)
        {
            return 1;
        }
    }

    na = a;
    nb = b;
    if (a + b <= capB)
    {
        na = 0;
        nb = a + b;
    }
    else
    {
        na = a - (capB - b);
        nb = capB;
    }
    if (isInPath(na, nb, depth) == 0)
    {
        if (dls(na, nb, depth + 1) == 1)
        {
            return 1;
        }
    }

    na = a;
    nb = b;
    if (a + b <= capA)
    {
        na = a + b;
        nb = 0;
    }
    else
    {
        na = capA;
        nb = b - (capA - a);
    }
    if (isInPath(na, nb, depth) == 0)
    {
        if (dls(na, nb, depth + 1) == 1)
        {
            return 1;
        }
    }

    return 0;
}

int main()
{
    int i;

    printf("Enter capacity of jar A: ");
    scanf("%d", &capA);
    printf("Enter capacity of jar B: ");
    scanf("%d", &capB);
    printf("Enter goal amount: ");
    scanf("%d", &goal);

    if (dls(0, 0, 0) == 1)
    {
        printf("Solution within depth %d:\n", DEPTH_LIMIT);
        for (i = 0; i <= solutionDepth; i++)
        {
            printf("Step %d: (%d,%d)\n", i, pathA[i], pathB[i]);
        }
    }
    else
    {
        printf("No solution within depth limit %d.\n", DEPTH_LIMIT);
    }

    return 0;
}
