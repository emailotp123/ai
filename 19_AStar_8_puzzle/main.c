#include <stdio.h>

#define SIZE 9
#define MAX_NODES 20000

typedef struct
{
    int s[SIZE];
    int parent;
    int g;
    int h;
    int f;
} Node;

Node nodes[MAX_NODES];
int openList[MAX_NODES];
int closedList[MAX_NODES];
int openCount;
int closedCount;
int nodeCount;
int goal[SIZE];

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

int manhattan(int s[SIZE])
{
    int pos[SIZE];
    int i;
    int h;

    for (i = 0; i < SIZE; i++)
    {
        pos[goal[i]] = i;
    }

    h = 0;
    for (i = 0; i < SIZE; i++)
    {
        int v;
        int gi;
        int r1;
        int c1;
        int r2;
        int c2;

        v = s[i];
        if (v == 0)
        {
            continue;
        }
        gi = pos[v];
        r1 = i / 3;
        c1 = i % 3;
        r2 = gi / 3;
        c2 = gi % 3;
        h += (r1 > r2 ? r1 - r2 : r2 - r1) + (c1 > c2 ? c1 - c2 : c2 - c1);
    }

    return h;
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

int addNode(int s[SIZE], int parent, int g)
{
    if (nodeCount >= MAX_NODES)
    {
        return -1;
    }
    copyState(nodes[nodeCount].s, s);
    nodes[nodeCount].parent = parent;
    nodes[nodeCount].g = g;
    nodes[nodeCount].h = manhattan(s);
    nodes[nodeCount].f = nodes[nodeCount].g + nodes[nodeCount].h;
    nodeCount++;
    return nodeCount - 1;
}

int findInList(int list[MAX_NODES], int count, int s[SIZE])
{
    int i;
    for (i = 0; i < count; i++)
    {
        if (statesEqual(nodes[list[i]].s, s))
        {
            return list[i];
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
    int found;
    int i;

    printf("Enter start state (9 numbers, 0 for blank): ");
    readState(start);
    printf("Enter goal state (9 numbers, 0 for blank): ");
    readState(goal);

    nodeCount = 0;
    openCount = 0;
    closedCount = 0;

    i = addNode(start, -1, 0);
    if (i == -1)
    {
        printf("Node limit reached.\n");
        return 0;
    }
    openList[openCount] = i;
    openCount++;

    found = -1;
    while (openCount > 0)
    {
        int bestPos;
        int idx;
        int blank;
        int r;
        int c;
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};

        bestPos = 0;
        for (i = 1; i < openCount; i++)
        {
            if (nodes[openList[i]].f < nodes[openList[bestPos]].f)
            {
                bestPos = i;
            }
        }

        idx = openList[bestPos];
        openList[bestPos] = openList[openCount - 1];
        openCount--;

        if (statesEqual(nodes[idx].s, goal))
        {
            found = idx;
            break;
        }

        closedList[closedCount] = idx;
        closedCount++;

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
            int g;
            int openIdx;
            int closedIdx;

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

            g = nodes[idx].g + 1;
            closedIdx = findInList(closedList, closedCount, next);
            if (closedIdx != -1)
            {
                continue;
            }

            openIdx = findInList(openList, openCount, next);
            if (openIdx != -1)
            {
                if (g < nodes[openIdx].g)
                {
                    nodes[openIdx].g = g;
                    nodes[openIdx].f = g + nodes[openIdx].h;
                    nodes[openIdx].parent = idx;
                }
            }
            else
            {
                int nidx;
                nidx = addNode(next, idx, g);
                if (nidx == -1)
                {
                    printf("Node limit reached.\n");
                    break;
                }
                openList[openCount] = nidx;
                openCount++;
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
