#include <stdio.h>

#define N 8
#define DEPTH_LIMIT 3

int col[N];
int partialCol[N];
int hasPartial;

int isSafe(int row, int c)
{
    int r;
    for (r = 0; r < row; r++)
    {
        if (col[r] == c)
        {
            return 0;
        }
        if ((r - row) == (col[r] - c) || (r - row) == (c - col[r]))
        {
            return 0;
        }
    }
    return 1;
}

void copyCols(int dest[N], int src[N])
{
    int i;
    for (i = 0; i < N; i++)
    {
        dest[i] = src[i];
    }
}

int dls(int row)
{
    int c;

    if (row == N)
    {
        return 1;
    }

    if (row == DEPTH_LIMIT)
    {
        if (hasPartial == 0)
        {
            copyCols(partialCol, col);
            hasPartial = 1;
        }
        return 0;
    }

    for (c = 0; c < N; c++)
    {
        if (isSafe(row, c) == 1)
        {
            col[row] = c;
            if (dls(row + 1) == 1)
            {
                return 1;
            }
            col[row] = -1;
        }
    }
    return 0;
}

void printBoard(int cols[N])
{
    int r;
    int c;
    for (r = 0; r < N; r++)
    {
        for (c = 0; c < N; c++)
        {
            if (cols[r] == c)
            {
                printf("Q ");
            }
            else
            {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main()
{
    int i;

    for (i = 0; i < N; i++)
    {
        col[i] = -1;
        partialCol[i] = -1;
    }
    hasPartial = 0;

    if (dls(0) == 1)
    {
        printf("Solution found within depth %d:\n", DEPTH_LIMIT);
        printBoard(col);
    }
    else
    {
        printf("No solution within depth limit %d.\n", DEPTH_LIMIT);
        if (hasPartial == 1)
        {
            printf("One partial placement at depth %d:\n", DEPTH_LIMIT);
            printBoard(partialCol);
        }
    }

    return 0;
}
