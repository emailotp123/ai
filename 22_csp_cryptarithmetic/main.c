#include <stdio.h>

int used[10];
int val[7];
int found;

int solve(int idx)
{
    int d;
    int S;
    int E;
    int N;
    int D;
    int M;
    int O;
    int R;
    int Y;
    int send;
    int more;
    int money;

    if (idx == 7)
    {
        S = val[0];
        E = val[1];
        N = val[2];
        D = val[3];
        M = 1;
        O = val[4];
        R = val[5];
        Y = val[6];

        send = S * 1000 + E * 100 + N * 10 + D;
        more = M * 1000 + O * 100 + R * 10 + E;
        money = M * 10000 + O * 1000 + N * 100 + E * 10 + Y;

        if (send + more == money)
        {
            printf("SEND=%d MORE=%d MONEY=%d\n", send, more, money);
            printf("S=%d E=%d N=%d D=%d M=%d O=%d R=%d Y=%d\n",
                   S, E, N, D, M, O, R, Y);
            found = 1;
            return 1;
        }
        return 0;
    }

    for (d = 0; d <= 9; d++)
    {
        if (used[d] == 0)
        {
            if (idx == 0 && d == 0)
            {
                continue;
            }
            if (d == 1)
            {
                continue;
            }
            used[d] = 1;
            val[idx] = d;
            if (solve(idx + 1) == 1)
            {
                return 1;
            }
            used[d] = 0;
        }
    }

    return 0;
}

int main()
{
    int i;

    for (i = 0; i < 10; i++)
    {
        used[i] = 0;
    }

    found = 0;
    solve(0);

    if (found == 0)
    {
        printf("No solution found.\n");
    }

    return 0;
}
