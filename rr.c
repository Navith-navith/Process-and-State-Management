#include <stdio.h>
#include "color.h"
#include "state.h"
#include <string.h>

struct ProcessRR {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int waiting;
    int turnaround;
    int completed;
};

void roundRobin() {
    int n, q;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter Time Quantum: ");
    scanf("%d", &q);

    struct ProcessRR p[n];

    // 🔹 Step 1: Process Creation
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival Time and Burst Time for P%d: ", i + 1);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
        p[i].remaining = p[i].burst;
        p[i].waiting = 0;
        p[i].turnaround = 0;
        p[i].completed = 0;

        createProcessState(p[i].pid);  // 🌟 P created → NEW
    }

    // 🔹 Step 2: All become READY
    printf("\nAll processes admitted -> State: READY\n");
    for (int i = 0; i < n; i++)
        changeState(p[i].pid, NEW, READY);

    int time = 0, done = 0;
    int colors[] = {11, 12, 14, 10, 13};
    typedef struct {
        int start;
        int end;
        int pid; // -1 for idle
    } Segment;
    Segment gantt[1000];
    int segCount = 0;

    printf("\nRound Robin Execution Started...\n");

    // 🔹 Step 3: Core Scheduling
    while (done < n) {
        int executed = 0;
        for (int i = 0; i < n; i++) {
            if (p[i].remaining > 0 && p[i].arrival <= time) {

                // 🌟 Before CPU executes:
                changeState(p[i].pid, READY, RUNNING);

                // Determine execution time
                int exec_time = (p[i].remaining < q) ? p[i].remaining : q;

                // Add segment to Gantt chart
                gantt[segCount].start = time;
                gantt[segCount].end = time + exec_time;
                gantt[segCount].pid = p[i].pid;
                segCount++;

                // Simulate CPU time passing
                time += exec_time;
                p[i].remaining -= exec_time;

                // 🌟 After CPU burst
                if (p[i].remaining == 0) {
                    // Process completed
                    p[i].completed = 1;
                    p[i].turnaround = time - p[i].arrival;
                    p[i].waiting = p[i].turnaround - p[i].burst;
                    changeState(p[i].pid, RUNNING, TERMINATED);
                    done++;
                } else {
                    // Process not done → goes back to ready
                    changeState(p[i].pid, RUNNING, WAITING);
                    changeState(p[i].pid, WAITING, READY);
                }

                executed = 1;
            }
        }

        if (!executed) {
            // CPU idle until next process arrives
            int nextArrival = 1e9;
            for (int i = 0; i < n; i++)
                if (!p[i].completed && p[i].arrival > time && p[i].arrival < nextArrival)
                    nextArrival = p[i].arrival;

            gantt[segCount].start = time;
            gantt[segCount].end = nextArrival;
            gantt[segCount].pid = -1; // idle
            segCount++;

            time = nextArrival;
        }
    }

    // 🔹 Step 4: Print Gantt chart
    printf("\nGantt Chart:\n");
    for (int i = 0; i < segCount; i++) {
        if (gantt[i].pid == -1) {
            setColor(8); // Gray for idle
            printf("| idle ");
        } else {
            setColor(colors[(gantt[i].pid - 1) % 5]);
            printf("| P%d ", gantt[i].pid);
        }
    }
    setColor(15);
    printf("|\n");

    // 🔹 Step 5: Print timeline
    printf("Time: ");
    for (int i = 0; i < segCount; i++)
        printf("%d\t", gantt[i].start);
    printf("%d\n\n", gantt[segCount - 1].end);

    // 🔹 Step 6: Display process table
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
