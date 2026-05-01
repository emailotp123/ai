#include <stdio.h>

#define MAX_STATES 100

typedef struct
{
    int m;
    int c;
    int b;
    int parent;
} Node;

Node nodes[MAX_STATES];
int queueArr[MAX_STATES];
int front;
int rear;
int nodeCount;
int visited[4][4][2];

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

int addNode(int m, int c, int b, int parent)
{
    if (nodeCount >= MAX_STATES)
    {
        return -1;
    }
    nodes[nodeCount].m = m;
    nodes[nodeCount].c = c;
    nodes[nodeCount].b = b;
    nodes[nodeCount].parent = parent;
    nodeCount++;
    return nodeCount - 1;
}

void printPath(int idx)
{
    int path[MAX_STATES];
    int len;
    int i;

    len = 0;
    while (idx != -1 && len < MAX_STATES)
    {
        path[len] = idx;
        len++;
        idx = nodes[idx].parent;
    }

    for (i = len - 1; i >= 0; i--)
    {
        printf("Step %d: (%d,%d) Boat:%s\n", (len - 1) - i, nodes[path[i]].m,
               nodes[path[i]].c, nodes[path[i]].b == 0 ? "L" : "R");
    }
}

int main()
{
    int dm[5] = {1, 2, 0, 0, 1};
    int dc[5] = {0, 0, 1, 2, 1};
    int i;
    int found;

    nodeCount = 0;
    front = 0;
    rear = 0;

    for (i = 0; i < 4; i++)
    {
        int j;
        for (j = 0; j < 4; j++)
        {
            visited[i][j][0] = 0;
            visited[i][j][1] = 0;
        }
    }

    i = addNode(3, 3, 0, -1);
    if (i == -1)
    {
        printf("Node limit reached.\n");
        return 0;
    }

    queueArr[rear] = i;
    rear++;
    visited[3][3][0] = 1;

    found = -1;
    while (front < rear)
    {
        int idx;
        int m;
        int c;
        int b;

        idx = queueArr[front];
        front++;

        m = nodes[idx].m;
        c = nodes[idx].c;
        b = nodes[idx].b;

        if (m == 0 && c == 0 && b == 1)
        {
            found = idx;
            break;
        }

        for (i = 0; i < 5; i++)
        {
            int nm;
            int nc;
            int nb;

            if (b == 0)
            {
                nm = m - dm[i];
                nc = c - dc[i];
                nb = 1;
            }
            else
            {
                nm = m + dm[i];
                nc = c + dc[i];
                nb = 0;
            }

            if (isValid(nm, nc) == 0)
            {
                continue;
            }
            if (visited[nm][nc][nb] == 1)
            {
                continue;
            }

            visited[nm][nc][nb] = 1;
            i = addNode(nm, nc, nb, idx);
            if (i == -1)
            {
                printf("Node limit reached.\n");
                break;
            }
            queueArr[rear] = i;
            rear++;
        }
    }

    if (found != -1)
    {
        printf("Solution path:\n");
        printPath(found);
    }
    else
    {
        printf("No solution found.\n");
    }

    return 0;
}
