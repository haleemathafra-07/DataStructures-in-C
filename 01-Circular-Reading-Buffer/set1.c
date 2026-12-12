#include <stdio.h>
#include <stdlib.h>

int *recording;
int N;
int front=-1,rear=-1,count=0;

void record(int x);
void oldest_reading();
void average_reading();
void discard_oldest_reading(int k);
void display_readings();

int main()
{
    int x,k;
    char choice;
    printf("Enter the number of readings to be recorded: ");
    scanf("%d", &N);
    if (N <= 0)
    {
       printf("Invalid capacity\n");
       return 1;
    }
    recording = (int *)malloc(N * sizeof(int));
    if (recording == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }
    
    do
    {
        printf("Enter your choice: \n");
        printf("R-> RECORD \n O-> OLDEST READING \n A-> AVERAGE READING \n C-> DISCARD OLDEST READING \n D->DISPLAY \n E-> EXIT \n");
        scanf(" %c", &choice);
        switch(choice)
        {
            case 'R':
            case 'r':
                    printf("Enter the reading: ");
                    scanf("%d", &x);
                    record(x);
                    break;
            case 'O':
            case 'o':
                    oldest_reading();
                    break;
            case 'A':
            case 'a':
                    average_reading();
                    break;
            case 'C':
            case 'c':
                    printf("Enter the number of oldest readings to discard: ");
                    scanf("%d", &k);
                    discard_oldest_reading(k);
                    break;
            case 'D':
            case 'd':
                    display_readings();
                    break;
            case 'E':
            case 'e':
                    printf("Exiting the program.\n");
                    break;
            default:
                    printf("Invalid choice. Please try again.\n");
        }
            
    } while (choice!='E' && choice!='e');
    free(recording);
    return 0;
}

void record(int x)
{
    if (count==N)
    {
        printf("THE OLDEST READING IS DISCARDED\n");
        front=(front+1)%N;
        count--;
    }
    rear=(rear+1)%N;
    recording[rear]=x;
    count++;
    if (front==-1)
    {
        front=0;
    }
}

void oldest_reading()
{
    if (count==0)
    {
        printf("NO READINGS RECORDED\n");
        return;
    }
    printf("OLDEST READING: %d\n", recording[front]);
}

void average_reading()
{
    if (count==0)
    {
        printf("NO READINGS RECORDED\n");
        return;
    }
    int sum=0;
    for (int i=0; i<count; i++)
    {
        sum+=recording[(front+i)%N];
    }
    printf("AVERAGE READING: %.2f\n", (float)sum/count);
}

void discard_oldest_reading(int k)
{
    if (k <= 0)
    {
        printf("INVALID NUMBER OF READINGS TO DISCARD\n");
        return;
    }
    if (count == 0)
    {
        printf("NO READINGS RECORDED\n");
        return;
    }
    if (k >= count)
    {
        int removed = count;
        front = -1;
        rear = -1;
        count = 0;
        printf("ONLY %d RECORDINGS WERE DISCARDED\n", removed);
        return;
    }
    front = (front + k) % N;
    count -= k;
    printf("%d readings discarded successfully\n", k);
}
void display_readings()
{
    if (count == 0)
    {
        printf("NO READINGS RECORDED\n");
        return;
    }
    printf("CURRENT READINGS: ");
    for (int i = 0; i < count; i++)
    {
        printf("%d ", recording[(front + i) % N]);
    }
    printf("\n");
}