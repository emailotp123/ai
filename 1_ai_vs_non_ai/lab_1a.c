#include <stdio.h>
int grid[9] = {2, 2, 2, 2, 2, 2, 2, 2, 2};
int moveCount = 1;
int findEmptyCornerOrEdge()
{
    if (grid[4] == 2)
        return 5;
    if (grid[1] == 2)
        return 2;
    if (grid[3] == 2)
        return 4;
    if (grid[5] == 2)
        return 6;
    if (grid[7] == 2)
        return 8;
    return 0;
}
int detectWinningMove(char player)
{
    int targetProduct;
    if (player == 'X')
        targetProduct = 18;
    else
        targetProduct = 50;
    int winLines[8][3] = {
        {0, 1, 2},
        {3, 4, 5},
        {6, 7, 8},
        {0, 3, 6},
        {1, 4, 7},
        {2, 5, 8},
        {0, 4, 8},
        {2, 4, 6}};
    for (int i = 0; i < 8; i++)
    {
        int pos1 = winLines[i][0];
        int pos2 = winLines[i][1];
        int pos3 = winLines[i][2];
        int cellProduct = grid[pos1] * grid[pos2] * grid[pos3];
        if (cellProduct == targetProduct)
        {
            if (grid[pos1] == 2)
                return pos1 + 1;
            if (grid[pos2] == 2)
                return pos2 + 1;
            if (grid[pos3] == 2)
                return pos3 + 1;
        }
    }
    return 0;
}
void placeMove(int position)
{
    if ((moveCount % 2) == 1)
        grid[position - 1] = 3;
    else
        grid[position - 1] = 5;
    moveCount++;
}
int evaluateWinner()
{
    int winLines[8][3] = {
        {0, 1, 2},
        {3, 4, 5},
        {6, 7, 8},
        {0, 3, 6},
        {1, 4, 7},
        {2, 5, 8},
        {0, 4, 8},
        {2, 4, 6}};
    for (int i = 0; i < 8; i++)
    {
        int pos1 = winLines[i][0];
        int pos2 = winLines[i][1];
        int pos3 = winLines[i][2];
        int lineProduct = grid[pos1] * grid[pos2] * grid[pos3];
        if (lineProduct == 27)
            return 3;
        if (lineProduct == 125)
            return 5;
    }
    return 0;
}
void displayGrid()
{
    printf("\n--- Current Board State ---\n");
    printf(" %d | %d | %d\n", grid[0], grid[1], grid[2]);
    printf("-----------\n");
    printf(" %d | %d | %d\n", grid[3], grid[4], grid[5]);
    printf("-----------\n");
    printf(" %d | %d | %d\n\n", grid[6], grid[7], grid[8]);
}
void computerMove()
{
    int nextMove;
    if (moveCount == 1)
        placeMove(1);
    else if (moveCount == 2)
    {
        if (grid[4] == 2)
            placeMove(5);
        else
            placeMove(1);
    }
    else if (moveCount == 3)
    {
        if (grid[8] == 2)
            placeMove(9);
        else
            placeMove(3);
    }
    else if (moveCount == 4)
    {
        nextMove = detectWinningMove('X');
        if (nextMove != 0)
            placeMove(nextMove);
        else
            placeMove(findEmptyCornerOrEdge());
    }
    else if (moveCount == 5)
    {
        nextMove = detectWinningMove('X');
        if (nextMove != 0)
            placeMove(nextMove);
        else
        {
            nextMove = detectWinningMove('O');
            if (nextMove != 0)
                placeMove(nextMove);
            else if (grid[6] == 2)
                placeMove(7);
            else
                placeMove(3);
        }
    }
    else if (moveCount == 6)
    {
        nextMove = detectWinningMove('O');
        if (nextMove != 0)
            placeMove(nextMove);
        else
        {
            nextMove = detectWinningMove('X');
            if (nextMove != 0)
                placeMove(nextMove);
            else
                placeMove(findEmptyCornerOrEdge());
        }
    }
    else if (moveCount == 7)
    {
        nextMove = detectWinningMove('X');
        if (nextMove != 0)
            placeMove(nextMove);
        else
        {
            nextMove = detectWinningMove('O');
            if (nextMove != 0)
                placeMove(nextMove);
            else
            {
                for (int i = 0; i < 9; i++)
                {
                    if (grid[i] == 2)
                    {
                        placeMove(i + 1);
                        break;
                    }
                }
            }
        }
    }
    else if (moveCount == 8)
    {
        nextMove = detectWinningMove('O');
        if (nextMove != 0)
            placeMove(nextMove);
        else
        {
            nextMove = detectWinningMove('X');
            if (nextMove != 0)
                placeMove(nextMove);
            else
            {
                for (int i = 0; i < 9; i++)
                {
                    if (grid[i] == 2)
                    {
                        placeMove(i + 1);
                        break;
                    }
                }
            }
        }
    }
    else if (moveCount == 9)
    {
        for (int i = 0; i < 9; i++)
        {
            if (grid[i] == 2)
            {
                placeMove(i + 1);
                break;
            }
        }
    }
}
int main()
{
    int userChoice, gameResult = 0;
    printf("=== TIC TAC TOE GAME ===\n");
    printf("Cell encoding: 2=Empty, 3=X, 5=O\n\n");
    while (moveCount <= 9)
    {
        displayGrid();
        printf("Choose your position (1-9): ");
        scanf("%d", &userChoice);
        if (userChoice < 1 || userChoice > 9 || grid[userChoice - 1] != 2)
        {
            printf("That position is invalid! Please try again.\n");
            continue;
        }
        placeMove(userChoice);
        gameResult = evaluateWinner();
        if (gameResult != 0 || moveCount > 9)
            break;
        computerMove();
        gameResult = evaluateWinner();
        if (gameResult != 0)
            break;
    }
    displayGrid();
    if (gameResult == 3)
        printf("*** Player X is the winner! ***\n");
    else if (gameResult == 5)
        printf("*** Player O is the winner! ***\n");
    else
        printf("*** Game ended in a draw! ***\n");

    return 0;
}