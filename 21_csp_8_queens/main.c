#include <stdio.h>

#define N 8

int col[N];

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

int solve(int row)
{
    int c;
    if (row == N)
    {
        return 1;
    }
    for (c = 0; c < N; c++)
    {
        if (isSafe(row, c) == 1)
        {
            col[row] = c;
            if (solve(row + 1) == 1)
            {
                return 1;
            }
            col[row] = -1;
        }
    }
    return 0;
}

void printBoard(void)
{
    int r;
    int c;
    for (r = 0; r < N; r++)
    {
        for (c = 0; c < N; c++)
        {
            if (col[r] == c)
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
    }

    if (solve(0) == 1)
    {
        printf("CSP solution:\n");
        printBoard();
    }
    else
    {
        printf("No solution found.\n");
    }

    return 0;
}
