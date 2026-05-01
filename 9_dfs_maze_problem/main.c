#include <stdio.h>

#define MAX 10

int maze[MAX][MAX];
int visited[MAX][MAX];
int pathR[MAX * MAX];
int pathC[MAX * MAX];
int pathLen;
int rows;
int cols;
int gr;
int gc;

int dfs(int r, int c)
{
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int i;

    visited[r][c] = 1;
    pathR[pathLen] = r;
    pathC[pathLen] = c;
    pathLen++;

    if (r == gr && c == gc)
    {
        return 1;
    }

    for (i = 0; i < 4; i++)
    {
        int nr;
        int nc;

        nr = r + dr[i];
        nc = c + dc[i];
        if (nr < 0 || nr >= rows || nc < 0 || nc >= cols)
        {
            continue;
        }
        if (maze[nr][nc] == 1 || visited[nr][nc] == 1)
        {
            continue;
        }
        if (dfs(nr, nc) == 1)
        {
            return 1;
        }
    }

    pathLen--;
    visited[r][c] = 0;
    return 0;
}

int main()
{
    int sr;
    int sc;
    int r;
    int c;

    printf("Enter rows and cols (max 10): ");
    scanf("%d %d", &rows, &cols);

    printf("Enter maze (0 free, 1 blocked):\n");
    for (r = 0; r < rows; r++)
    {
        for (c = 0; c < cols; c++)
        {
            scanf("%d", &maze[r][c]);
            visited[r][c] = 0;
        }
    }

    printf("Enter start (row col): ");
    scanf("%d %d", &sr, &sc);
    printf("Enter goal (row col): ");
    scanf("%d %d", &gr, &gc);

    pathLen = 0;
    if (dfs(sr, sc) == 1)
    {
        printf("Path:\n");
        for (r = 0; r < pathLen; r++)
        {
            printf("(%d,%d) ", pathR[r], pathC[r]);
        }
        printf("\n");
    }
    else
    {
        printf("No path found.\n");
    }

    return 0;
}
