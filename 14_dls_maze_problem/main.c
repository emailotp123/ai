#include <stdio.h>

#define MAX 10
#define DEPTH_LIMIT 3

int maze[MAX][MAX];
int visited[MAX][MAX];
int pathR[DEPTH_LIMIT + 1];
int pathC[DEPTH_LIMIT + 1];
int solutionDepth;
int rows;
int cols;
int gr;
int gc;

int dls(int r, int c, int depth)
{
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int i;

    visited[r][c] = 1;
    pathR[depth] = r;
    pathC[depth] = c;

    if (r == gr && c == gc)
    {
        solutionDepth = depth;
        return 1;
    }

    if (depth == DEPTH_LIMIT)
    {
        visited[r][c] = 0;
        return 0;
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
        if (dls(nr, nc, depth + 1) == 1)
        {
            return 1;
        }
    }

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

    if (dls(sr, sc, 0) == 1)
    {
        printf("Path within depth %d:\n", DEPTH_LIMIT);
        for (r = 0; r <= solutionDepth; r++)
        {
            printf("(%d,%d) ", pathR[r], pathC[r]);
        }
        printf("\n");
    }
    else
    {
        printf("No path within depth limit %d.\n", DEPTH_LIMIT);
    }

    return 0;
}
