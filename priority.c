#include <stdio.h>
#include "color.h"
#include "state.h"
#include <string.h>

struct ProcessPR {
    int pid;
    int arrival;
    int burst;
    int priority;
    int waiting;
    int turnaround;
    int completed;
};

void priorityScheduling() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct ProcessPR p[n];

    // 🔹 Step 1: Process creation
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival Time, Burst Time, and Priority for P%d: ", i + 1);
        scanf("%d %d %d", &p[i].arrival, &p[i].burst, &p[i].priority);
        p[i].waiting = 0;
        p[i].turnaround = 0;
        p[i].completed = 0;

        createProcessState(p[i].pid); // 🌟 P created → NEW
    }

    // 🔹 Step 2: All processes admitted → READY
    printf("\nAll processes admitted -> State: READY\n");
    for (int i = 0; i < n; i++)
        changeState(p[i].pid, NEW, READY);

    int time = 0, done = 0;
    int colors[] = {11, 12, 14, 10, 13};

    typedef struct {
        int start, end, pid;
    } Segment;

    Segment gantt[1000];
    int segCount = 0;

    printf("\nPriority Scheduling Execution Started...\n");

    // 🔹 Step 3: Scheduling loop
    while (done < n) {
        int idx = -1, minPr = 1e9;

        // Find process with highest priority (lowest number)
        for (int i = 0; i < n; i++) {
            if (!p[i].completed && p[i].arrival <= time) {
                if (p[i].priority < minPr) {
                    minPr = p[i].priority;
                    idx = i;
                } else if (p[i].priority == minPr && p[i].arrival < p[idx].arrival) {
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            // CPU idle
            int nextArrival = 1e9;
            for (int i = 0; i < n; i++)
                if (!p[i].completed && p[i].arrival > time && p[i].arrival < nextArrival)
                    nextArrival = p[i].arrival;

            gantt[segCount].start = time;
            gantt[segCount].end = nextArrival;
            gantt[segCount].pid = -1;
            segCount++;

            time = nextArrival;
        } else {
            // 🌟 Before execution
            changeState(p[idx].pid, READY, RUNNING);

            gantt[segCount].start = time;
            gantt[segCount].end = time + p[idx].burst;
            gantt[segCount].pid = p[idx].pid;
            segCount++;

            p[idx].waiting = time - p[idx].arrival;
            time += p[idx].burst;
            p[idx].turnaround = p[idx].waiting + p[idx].burst;
            p[idx].completed = 1;
            done++;

            // 🌟 After execution
            changeState(p[idx].pid, RUNNING, TERMINATED);
        }
    }

    // 🔹 Step 4: Print Gantt Chart
    printf("\nGantt Chart:\n");
    for (int i = 0; i < segCount; i++) {
        if (gantt[i].pid == -1) {
            setColor(8);
            printf("| idle ");
        } else {
            setColor(colors[(gantt[i].pid - 1) % 5]);
            printf("| P%d ", gantt[i].pid);
        }
    }
    setColor(15);
    printf("|\nTime: ");
    for (int i = 0; i < segCount; i++)
        printf("%d\t", gantt[i].start);
    printf("%d\n\n", gantt[segCount - 1].end);

    // 🔹 Step 5: Process Table
    printf("+-----+--------+-------+---------+------------+\n");
    printf("| PID | Arrival | Burst | Waiting | Turnaround |\n");
    printf("+-----+--------+-------+---------+------------+\n");

    float total_wait = 0, total_tat = 0;
    for (int i = 0; i < n; i++) {
        printf("| P%-3d| %-7d| %-6d| %-8d| %-10d|\n",
               p[i].pid, p[i].arrival, p[i].burst, p[i].waiting, p[i].turnaround);
        total_wait += p[i].waiting;
        total_tat += p[i].turnaround;
    }

    printf("+-----+--------+-------+---------+------------+\n");
    printf("\nAverage Waiting Time = %.2f\n", total_wait / n);
    printf("Average Turnaround Time = %.2f\n", total_tat / n);
}
