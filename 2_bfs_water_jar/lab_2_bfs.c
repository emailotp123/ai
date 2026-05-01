#include <stdio.h>
#include <string.h>
#define MAX 50
struct State
{
    int jug_4_ltr;
    int jug_3_ltr;
    int parent;
    char action[20];
};
struct State queue[MAX];
int visited[5][4];
int front = 0, rear = 0;
void addState(int a, int b, int parent, char action[])
{
    if (!visited[a][b])
    {
        visited[a][b] = 1;
        queue[rear].jug_4_ltr = a;
        queue[rear].jug_3_ltr = b;
        queue[rear].parent = parent;
        strcpy(queue[rear].action, action);
        rear++;
    }
}
int bfs()
{
    printf("\nBFS Traversal\n");
    printf("-------------\n");
    addState(0, 0, -1, "Start State");
    while (front < rear)
    {
        int a = queue[front].jug_4_ltr;
        int b = queue[front].jug_3_ltr;
        printf("Dequeue: (4-L=%d, 3-L=%d) | %s\n", a, b, queue[front].action);
        if (a == 2)
        {
            return front;
        }
        int prevRear = rear;
        addState(4, b, front, "Fill 4-L Jug");
        addState(a, 3, front, "Fill 3-L Jug");
        addState(0, b, front, "Empty 4-L Jug");
        addState(a, 0, front, "Empty 3-L Jug");
        // 4 ->3
        int transfer = (a < (3 - b)) ? a : (3 - b);
        addState(a - transfer, b + transfer, front, "Transfer 4->3");
        // 3 -> 4
        transfer = (b < (4 - a)) ? b : (4 - a);
        addState(a + transfer, b - transfer, front, "Transfer 3->4");
        for (int i = prevRear; i < rear; i++)
        {
            printf("  Enqueue: (4-L=%d, 3-L=%d) | %s\n",
                   queue[i].jug_4_ltr,
                   queue[i].jug_3_ltr,
                   queue[i].action);
        }
        front++;
    }
    return -1;
}
void printPath(int index)
{
    int path[MAX];
    int count = 0;
    while (index != -1)
    {
        path[count++] = index;
        index = queue[index].parent;
    }
    printf("\n========================================================\n");
    printf("| Move |     Operation        | 4-Ltr | 3-Ltr |\n");
    printf("========================================================\n");
    int step = 1;
    for (int i = count - 1; i >= 0; i--)
    {
        printf("| %-4d | %-20s | %-5d | %-5d |\n",
               step++,
               queue[path[i]].action,
               queue[path[i]].jug_4_ltr,
               queue[path[i]].jug_3_ltr);
    }
    printf("========================================================\n");
}
int main()
{
    printf("Water Jug Problem Solver (BFS)\n");
    printf("Target: Measure exactly 2 liters using 4L and 3L jugs\n");

    int goalIndex = bfs();
    if (goalIndex != -1)
    {
        printPath(goalIndex);
        printf("\n>> Solution Found! Target of 2 liters achieved in 4-liter jug <<\n");
    }
    else
    {
        printf("No solution exists for this problem.\n");
    }
    return 0;
}
