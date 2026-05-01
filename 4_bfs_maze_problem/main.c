#include <stdio.h>

#define MAX 10

int maze[MAX][MAX];
int visited[MAX][MAX];
int parentR[MAX][MAX];
int parentC[MAX][MAX];

void initArrays(int rows, int cols)
{
    int r;
    int c;
    for (r = 0; r < rows; r++)
    {
        for (c = 0; c < cols; c++)
        {
            visited[r][c] = 0;
            parentR[r][c] = -1;
            parentC[r][c] = -1;
        }
    }
}

int main()
{
    int rows;
    int cols;
    int sr;
    int sc;
    int gr;
    int gc;
    int qr[MAX * MAX];
    int qc[MAX * MAX];
    int front;
    int rear;
    int found;
    int r;
    int c;
    int i;

    printf("Enter rows and cols (max 10): ");
    scanf("%d %d", &rows, &cols);

    printf("Enter maze (0 free, 1 blocked):\n");
    for (r = 0; r < rows; r++)
    {
        for (c = 0; c < cols; c++)
        {
            scanf("%d", &maze[r][c]);
        }
    }

    printf("Enter start (row col): ");
    scanf("%d %d", &sr, &sc);
    printf("Enter goal (row col): ");
    scanf("%d %d", &gr, &gc);

    initArrays(rows, cols);

    front = 0;
    rear = 0;
    found = 0;

    qr[rear] = sr;
    qc[rear] = sc;
    rear++;
    visited[sr][sc] = 1;

    while (front < rear)
    {
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};

        r = qr[front];
        c = qc[front];
        front++;

        if (r == gr && c == gc)
        {
            found = 1;
            break;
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

            visited[nr][nc] = 1;
            parentR[nr][nc] = r;
            parentC[nr][nc] = c;
            qr[rear] = nr;
            qc[rear] = nc;
            rear++;
        }
    }

    if (found == 1)
    {
        int pathR[MAX * MAX];
        int pathC[MAX * MAX];
        int len;

        len = 0;
        r = gr;
        c = gc;
        while (r != -1 && c != -1)
        {
            pathR[len] = r;
            pathC[len] = c;
            len++;
            i = parentR[r][c];
            c = parentC[r][c];
            r = i;
        }

        printf("Path:\n");
        for (i = len - 1; i >= 0; i--)
        {
            printf("(%d,%d) ", pathR[i], pathC[i]);
        }
        printf("\n");
    }
    else
    {
        printf("No path found.\n");
    }

    return 0;
}
