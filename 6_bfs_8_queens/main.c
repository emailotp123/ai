#include <stdio.h>

#define N 8
#define MAX_STATES 20000

typedef struct
{
    int row;
    int col[N];
    int parent;
} Node;

Node nodes[MAX_STATES];
int queueArr[MAX_STATES];
int front;
int rear;
int nodeCount;

int isSafe(int col[N], int row, int c)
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

int addNode(int row, int col[N], int parent)
{
    if (nodeCount >= MAX_STATES)
    {
        return -1;
    }
    nodes[nodeCount].row = row;
    copyCols(nodes[nodeCount].col, col);
    nodes[nodeCount].parent = parent;
    nodeCount++;
    return nodeCount - 1;
}

void printBoard(int col[N])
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
    int startCol[N];
    int i;
    int found;

    for (i = 0; i < N; i++)
    {
        startCol[i] = -1;
    }

    nodeCount = 0;
    front = 0;
    rear = 0;

    i = addNode(0, startCol, -1);
    if (i == -1)
    {
        printf("Node limit reached.\n");
        return 0;
    }
    queueArr[rear] = i;
    rear++;

    found = -1;
    while (front < rear)
    {
        int idx;
        int row;
        int c;
        int nextCol[N];

        idx = queueArr[front];
        front++;
        row = nodes[idx].row;

        if (row == N)
        {
            found = idx;
            break;
        }

        for (c = 0; c < N; c++)
        {
            if (isSafe(nodes[idx].col, row, c) == 1)
            {
                copyCols(nextCol, nodes[idx].col);
                nextCol[row] = c;
                i = addNode(row + 1, nextCol, idx);
                if (i == -1)
                {
                    printf("Node limit reached.\n");
                    break;
                }
                queueArr[rear] = i;
                rear++;
            }
        }
    }

    if (found != -1)
    {
        printf("BFS solution:\n");
        printBoard(nodes[found].col);
    }
    else
    {
        printf("No solution found.\n");
    }

    return 0;
}
