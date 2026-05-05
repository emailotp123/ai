#include <stdio.h>
#include <string.h>

#define DEPTH_LIMIT 3

int goal[9] = {1, 2, 3, 8, 0, 4, 7, 6, 5};

void print_board(int *b)
{
    for (int i = 0; i < 9; i++)
    {
        printf("%d ", b[i]);
        if ((i + 1) % 3 == 0)
            printf("\n");
    }
    printf("\n");
}

int is_goal(int *b)
{
    return memcmp(b, goal, 9 * sizeof(int)) == 0;
}

int moves[4] = {-3, 3, -1, 1};

int dls(int *board, int blank, int depth, int path[][9], int *path_len)
{
    memcpy(path[*path_len], board, 9 * sizeof(int));
    (*path_len)++;

    if (is_goal(board))
        return 1;
    if (depth == 0)
    {
        (*path_len)--;
        return 0;
    }

    for (int i = 0; i < 4; i++)
    {
        int nb = blank + moves[i];
        if (nb < 0 || nb > 8)
            continue;
        if (moves[i] == -1 && blank % 3 == 0)
            continue;
        if (moves[i] == 1 && blank % 3 == 2)
            continue;

        int tmp[9];
        memcpy(tmp, board, 9 * sizeof(int));
        tmp[blank] = tmp[nb];
        tmp[nb] = 0;

        if (dls(tmp, nb, depth - 1, path, path_len))
            return 1;
    }

    (*path_len)--;
    return 0;
}

int main()
{
    int start[9] = {2, 8, 3, 1, 6, 4, 7, 0, 5};
    int blank = 0;
    for (int i = 0; i < 9; i++)
        if (start[i] == 0)
            blank = i;

    printf("Initial state:\n");
    print_board(start);
    printf("DLS (depth limit = %d):\n\n", DEPTH_LIMIT);

    int path[DEPTH_LIMIT + 2][9];
    int path_len = 0;

    if (dls(start, blank, DEPTH_LIMIT, path, &path_len))
    {
        printf("Goal reached!\n\n");
        for (int i = 0; i < path_len; i++)
            print_board(path[i]);
    }
    else
    {
        printf("No solution within depth %d.\n", DEPTH_LIMIT);
    }

    return 0;
}