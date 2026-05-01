#include <stdio.h>
#include <stdbool.h>

#define MAX 5

bool visited[MAX][MAX];

typedef struct
{
    int x, y;
    char action[20];
} State;

State path[100];
int step = 0;

void printPath()
{
    printf("\nStep Action           4-Gallon 3-Gallon\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < step; i++)
    {
        printf("%-5d %-15s %-8d %-8d\n",
               i + 1,
               path[i].action,
               path[i].x,
               path[i].y);
    }
}

bool dfs(int x, int y, int target, const char *action)
{

    if (visited[x][y])
        return false;

    visited[x][y] = true;

    path[step].x = x;
    path[step].y = y;
    snprintf(path[step].action, sizeof(path[step].action), "%s", action);
    step++;
    printf("Visit: %-12s (4-G=%d, 3-G=%d)\n", action, x, y);

    // Goal check
    if (x == target || y == target)
    {
        printPath();
        printf("\nTarget reached!\n");
        return true;
    }
    // Fill 4L
    if (dfs(4, y, target, "Fill 4"))
        return true;

    // Fill 3L
    if (dfs(x, 3, target, "Fill 3"))
        return true;

    // Empty 4L
    if (dfs(0, y, target, "Empty 4"))
        return true;

    // Empty 3L
    if (dfs(x, 0, target, "Empty 3"))
        return true;

    // Pour 4 → 3
    int pour = (x < (3 - y)) ? x : (3 - y);
    if (dfs(x - pour, y + pour, target, "Pour 4->3"))
        return true;

    // Pour 3 → 4
    pour = (y < (4 - x)) ? y : (4 - x);
    if (dfs(x + pour, y - pour, target, "Pour 3->4"))
        return true;

    // Backtrack
    printf("Backtrack:       (4-G=%d, 3-G=%d)\n", x, y);
    step--;
    return false;
}

int main()
{

    int target = 2;

    printf("Water Jug Problem Solver (DFS)\n");
    printf("Target: Measure exactly 2 liters using 4L and 3L jugs\n\n");
    printf("DFS Traversal\n");
    printf("-------------\n");

    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++)
            visited[i][j] = false;
    step = 0;

    if (dfs(0, 0, target, "Initial"))
    {
        printf("\nDFS Solution Path\n");
        printPath();
    }

    return 0;
}
