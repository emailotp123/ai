#include <stdio.h>

#define SIZE 9
#define MAX_NODES 20000

typedef struct
{
    int s[SIZE];
    int parent;
    char move;
} Node;

Node nodes[MAX_NODES];
int queueArr[MAX_NODES];
int front;
int rear;
int nodeCount;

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

int findState(int s[SIZE])
{
    int i;
    for (i = 0; i < nodeCount; i++)
    {
        if (statesEqual(nodes[i].s, s))
        {
            return i;
        }
    }
    return -1;
}

int addNode(int s[SIZE], int parent, char move)
{
    if (nodeCount >= MAX_NODES)
    {
        return -1;
    }
    copyState(nodes[nodeCount].s, s);
    nodes[nodeCount].parent = parent;
    nodes[nodeCount].move = move;
    nodeCount++;
    return nodeCount - 1;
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

void printPath(int idx)
{
    int path[MAX_NODES];
    int len;
    int i;

    len = 0;
    while (idx != -1 && len < MAX_NODES)
    {
        path[len] = idx;
        len++;
        idx = nodes[idx].parent;
    }

    for (i = len - 1; i >= 0; i--)
    {
        printf("\nStep %d:", (len - 1) - i);
        printState(nodes[path[i]].s);
    }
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
    int start[SIZE];
    int goal[SIZE];
    int found;
    int i;

    printf("Enter start state (9 numbers, 0 for blank): ");
    readState(start);
    printf("Enter goal state (9 numbers, 0 for blank): ");
    readState(goal);

    nodeCount = 0;
    front = 0;
    rear = 0;

    i = addNode(start, -1, 'S');
    if (i == -1)
    {
        printf("Queue full.\n");
        return 0;
    }
    queueArr[rear] = i;
    rear++;

    found = -1;
    while (front < rear)
    {
        int idx;
        int blank;
        int r;
        int c;
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};
        char mv[4] = {'U', 'D', 'L', 'R'};

        idx = queueArr[front];
        front++;

        if (statesEqual(nodes[idx].s, goal))
        {
            found = idx;
            break;
        }

        printf("\nExpanding:");
        printState(nodes[idx].s);

        blank = getBlank(nodes[idx].s);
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
            copyState(next, nodes[idx].s);
            t = next[nb];
            next[nb] = next[blank];
            next[blank] = t;

            if (findState(next) == -1)
            {
                int nidx;
                nidx = addNode(next, idx, mv[i]);
                if (nidx == -1)
                {
                    printf("Node limit reached.\n");
                    break;
                }
                queueArr[rear] = nidx;
                rear++;
            }
        }
    }

    if (found != -1)
    {
        printf("\nSolution path:");
        printPath(found);
    }
    else
    {
        printf("\nNo solution found.\n");
    }

    return 0;
}
