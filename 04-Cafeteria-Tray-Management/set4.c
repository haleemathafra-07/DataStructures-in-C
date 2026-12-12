#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 1000
#define TRAYS 5

// Customer structure
char line[MAX][50];
int front = -1, rear = -1, count = 0;

// Tray stack
int dispenser[MAX];
int top = -1;

int usage[TRAYS] = {0};
int in_use[TRAYS] = {0};

int L, T;

// Queue functions
void enqueue(char name[])
{
    rear = (rear + 1) % L;
    strcpy(line[rear], name);
    count++;
    if (front == -1)
        front = 0;
}

void dequeue()
{
    if (front == rear)
    {
        front = -1;
        rear = -1;
    }
    else
    {
        front = (front + 1) % L;
    }
    count--;
}

// Stack functions
void push(int id)
{
    top++;
    dispenser[top] = id;
}

int pop()
{
    int id = dispenser[top];
    top--;
    return id;
}

int main()
{
    char command[20];
    char name[50];
    int id;

    printf("Enter the number of trays and the line length: ");
    scanf("%d %d", &T, &L);

    // Load trays 101 to 105
    for (int i = 101; i <= 105; i++)
    {
        if (top < T - 1)
            push(i);
    }

    printf("Enter commands (ARRIVE, SERVE, RETURN, STATUS, END):\n");
    while (scanf("%s", command) != EOF)
    {
        if (strcmp(command, "ARRIVE") == 0)
        {
            printf("Enter customer name: ");
            scanf("%s", name);
            if (count == L)
            {
                printf("LINE FULL - %s turned away\n", name);
            }
            else
            {
                enqueue(name);
            }
        }

        else if (strcmp(command, "SERVE") == 0)
        {
            if (count == 0)
            {
                printf("NO CUSTOMER\n");
            }
            else if (top == -1)
            {
                printf("NO TRAY - %s keeps waiting\n", line[front]);
            }
            else
            {
                strcpy(name, line[front]);
                dequeue();
                id = pop();

                in_use[id - 101] = 1;
                usage[id - 101]++;

                printf("%s gets tray %d\n", name, id);
            }
        }

        else if (strcmp(command, "RETURN") == 0)
        {
            printf("Enter tray ID to return: ");
            scanf("%d", &id);

            if (id < 101 || id > 105 || !in_use[id - 101])
            {
                printf("INVALID\n");
            }
            else if (top == T - 1)
            {
                printf("DISPENSER FULL\n");
            }
            else
            {
                push(id);
                in_use[id - 101] = 0;
            }
        }

        else if (strcmp(command, "STATUS") == 0)
        {
            printf("LINE: ");

            if (count == 0)
                printf("EMPTY");

            int i = front;

            for (int j = 0; j < count; j++)
            {
                printf("%s ", line[i]);
                i = (i + 1) % L;
            }

            printf("\nDISPENSER: ");

            if (top == -1)
                printf("EMPTY");

            for (int j = top; j >= 0; j--)
            {
                printf("%d ", dispenser[j]);
            }

            printf("\n");
        }

        else if (strcmp(command, "END") == 0)
        {
            break;
        }
        else
        {
            printf("INVALID COMMAND\n");
        }
    }

    // Print tray usage counts
    for (int i = 0; i < TRAYS; i++)
    {
        printf("%d:%d  ", 101 + i, usage[i]);
    }

    return 0;
}
