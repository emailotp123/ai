#include <stdio.h>

// O -> AI | X -> player

char board[3][3] = {
    {'_', '_', '_'},
    {'_', '_', '_'},
    {'_', '_', '_'}};
int isMovesLeft()
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == '_')
                return 1;
    return 0;
}
int evaluate()
{
    for (int row = 0; row < 3; row++)
    {
        if (board[row][0] == board[row][1] &&
            board[row][1] == board[row][2])
        {
            if (board[row][0] == 'O')
                return +10;
            if (board[row][0] == 'X')
                return -10;
        }
    }
    for (int col = 0; col < 3; col++)
    {
        if (board[0][col] == board[1][col] &&
            board[1][col] == board[2][col])
        {
            if (board[0][col] == 'O')
                return +10;
            if (board[0][col] == 'X')
                return -10;
        }
    }
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
    {
        if (board[0][0] == 'O')
            return +10;
        if (board[0][0] == 'X')
            return -10;
    }
    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
    {
        if (board[0][2] == 'O')
            return +10;
        if (board[0][2] == 'X')
            return -10;
    }
    return 0;
}

// isMax -> 1 ( AI playing )
// isMax -> 0 ( Player playing )
int minimax(int isMax)
{
    int score = evaluate();
    if (score == 10 || score == -10)
        return score;
    if (!isMovesLeft())
        return 0;
    // If AI's turn ( Max Player )
    if (isMax)
    {
        int best = -1000;
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == '_')
                {
                    board[i][j] = 'O';
                    best = (best > minimax(0)) ? best : minimax(0);
                    board[i][j] = '_';
                }
            }
        }
        return best;
    }
    else
    {
        // Player will try to Minimize
        int best = 1000;
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == '_')
                {
                    board[i][j] = 'X';
                    best = (best < minimax(1)) ? best : minimax(1);
                    board[i][j] = '_';
                }
            }
        }
        return best;
    }
}
void findBestMove()
{
    int bestVal = -1000;
    int bestRow = -1, bestCol = -1;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == '_')
            {
                board[i][j] = 'O';
                // AI has placed, now check the Oponents score after this
                int moveVal = minimax(0);
                board[i][j] = '_';
                if (moveVal > bestVal)
                {
                    bestRow = i;
                    bestCol = j;
                    bestVal = moveVal;
                }
            }
        }
    }
    board[bestRow][bestCol] = 'O';
}
void printBoard()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
            printf("%c ", board[i][j]);
        printf("\n");
    }
}
int main()
{
    printf("AI Tic Tac Toe using Minimax\n");
    while (isMovesLeft())
    {
        int r, c;
        printBoard();
        printf("Enter your move (row col): ");
        scanf("%d %d", &r, &c);
        if (board[r][c] != '_')
        {
            printf("Invalid move!\n");
            continue;
        }
        board[r][c] = 'X';
        if (evaluate() == -10)
            break;
        findBestMove();
        if (evaluate() == 10)
            break;
    }
    printBoard();
    int result = evaluate();
    if (result == 10)
        printf("AI Wins\n");
    else if (result == -10)
        printf("Player Wins\n");
    else
        printf("Draw\n");
    return 0;
}