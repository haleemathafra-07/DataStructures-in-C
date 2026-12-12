#include <stdio.h>
#include <string.h>
#define MAX 1000

typedef struct
{
    char id[20];
    int arrival;
    int pages;
    int remaining;
} Job;

Job queue[MAX + 1];

int front = -1, rear = -1, count = 0;
int capacity;

// Queue functions
void enqueue(Job j)
{
    rear = (rear + 1) % capacity;
    queue[rear] = j;
    count++;
    if (front == -1)
        front = 0;
}

Job dequeue()
{
    Job j = queue[front];

    if (front == rear)
    {
        front = -1;
        rear = -1;
    }
    else
    {
        front = (front + 1) % capacity;
    }
    count--;
    return j;
}

int main()
{
    int M, Q, n;
    int time, next = 0; // Current time and index of the next job
    int finished = 0;
    double total_turnaround = 0;

    Job jobs[MAX];
    Job current;
    printf("Enter the maximum number of jobs\n The maximum pages at a time\n and the number of jobs: ");
    scanf("%d %d %d", &M, &Q, &n);
// Set the capacity of the queue to M + 1 to distinguish between full and empty states
    capacity = M + 1;

    printf("Enter the job ID, arrival time, and number of pages for each job:\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%s %d %d", jobs[i].id, &jobs[i].arrival, &jobs[i].pages);
        jobs[i].remaining = jobs[i].pages;
    }

    if (n == 0)
        return 0;

    // First job goes directly to the printer
    current = jobs[next];
    time = current.arrival;
    next++;

    // Add other jobs that have already arrived
    while (next < n && jobs[next].arrival <= time)
    {
        if (count < M)
            enqueue(jobs[next]);
        else
            printf("t=%d %s TURNED AWAY\n",jobs[next].arrival, jobs[next].id);
        next++;
    }

    while (finished < n)
    {
        int printed;
        // Print at most Q pages
        if (current.remaining > Q)
            printed = Q;
        else
            printed = current.remaining;

        current.remaining -= printed;
        time += printed;

        // Add new arrivals before returning current job
        while (next < n && jobs[next].arrival <= time)
        {
            if (count < M)
                enqueue(jobs[next]);
            else
                printf("t=%d %s TURNED AWAY\n",jobs[next].arrival, jobs[next].id);
            next++;
        }

        // If pages remain, return job to the queue
        if (current.remaining > 0)
        {
            enqueue(current);
        }
        else
        {
            printf("t=%d %s DONE\n", time, current.id);
            total_turnaround += time - current.arrival;
            finished++;
        }

        // Select the next job
        if (count > 0)
        {
            current = dequeue();
        }
        else if (next < n)
        {
            // Printer waits for the next arrival
            current = jobs[next];
            time = current.arrival;
            next++;

            // Add other jobs arriving at the same time
            while (next < n && jobs[next].arrival <= time)
            {
                if (count < M)
                    enqueue(jobs[next]);
                else
                    printf("t=%d %s TURNED AWAY\n",jobs[next].arrival, jobs[next].id);
                next++;
            }
        }
        else
        {
            break;
        }
    }

    if (finished > 0)
    {
        printf("Average turnaround = %.2f s\n", total_turnaround / finished);
    }

    return 0;
}
