#include <stdio.h>

#define SIZE 9

int board[SIZE];
int magic[SIZE] = {8, 1, 6, 3, 5, 7, 4, 9, 2};

void printBoard()
{
    printf("\n--- Current Board State ---\n");
    printf(" %d | %d | %d\n", board[0], board[1], board[2]);
    printf("-----------\n");
    printf(" %d | %d | %d\n", board[3], board[4], board[5]);
    printf("-----------\n");
    printf(" %d | %d | %d\n\n", board[6], board[7], board[8]);
}

int checkWinner(int player)
{
    int i;
    int j;
    int k;
    int sum;

    for (i = 0; i < SIZE; i++)
    {
        if (board[i] == player)
        {
            for (j = i + 1; j < SIZE; j++)
            {
                if (board[j] == player)
                {
                    for (k = j + 1; k < SIZE; k++)
                    {
                        if (board[k] == player)
                        {
                            sum = magic[i] + magic[j] + magic[k];
                            if (sum == 15)
                                return 1;
                        }
                    }
                }
            }
        }
    }

    return 0;
}

void initBoard()
{
    int i;

    for (i = 0; i < SIZE; i++)
    {
        board[i] = 0;
    }
}

int findMachineMove()
{
    int i;

    if (board[4] == 0)
        return 5;

    for (i = 0; i < SIZE; i++)
    {
        if (board[i] == 0)
            return i + 1;
    }

    return 0;
}

int main()
{
    int move;
    int turn = 1;
    int winner = 0;

    initBoard();

    printf("=== TIC TAC TOE (NON-AI) ===\n");
    printf("Magic square method: any 3 cells summing to 15 wins.\n");
    printf("Human = 1, Machine = 2\n\n");

    while (turn <= SIZE && winner == 0)
    {
        printBoard();
        if (turn % 2 == 1)
        {
            printf("Human, choose position (1-9): ");
            scanf("%d", &move);

            if (move < 1 || move > 9 || board[move - 1] != 0)
            {
                printf("Invalid move. Try again.\n");
                continue;
            }

            board[move - 1] = 1;
        }
        else
        {
            move = findMachineMove();
            if (move == 0)
                break;
            printf("Machine chooses position %d.\n", move);
            board[move - 1] = 2;
        }

        if (checkWinner(1))
        {
            winner = 1;
            break;
        }

        if (checkWinner(2))
        {
            winner = 2;
            break;
        }

        turn++;
    }

    printBoard();

    if (winner == 1)
        printf("*** Human wins! ***\n");
    else if (winner == 2)
        printf("*** Machine wins! ***\n");
    else
        printf("*** Game ended in a draw! ***\n");

    return 0;
}
