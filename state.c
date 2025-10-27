#include <stdio.h>
#include <string.h>
#include "color.h"

// Enum for readability
typedef enum {
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
} ProcessState;

// Function to convert enum to readable string
const char* getStateName(ProcessState state) {
    switch (state) {
        case NEW: return "NEW";
        case READY: return "READY";
        case RUNNING: return "RUNNING";
        case WAITING: return "WAITING";
        case TERMINATED: return "TERMINATED";
        default: return "UNKNOWN";
    }
}

// Print state transition with color
void changeState(int pid, ProcessState from, ProcessState to) {
    setColor(14); // Yellow for state transitions
    printf("P%d: %s → ", pid, getStateName(from));

    switch (to) {
        case NEW: setColor(11); break;        // Cyan
        case READY: setColor(10); break;      // Green
        case RUNNING: setColor(12); break;    // Red
        case WAITING: setColor(13); break;    // Magenta
        case TERMINATED: setColor(8); break;  // Gray
        default: setColor(15); break;
    }

    printf("%s\n", getStateName(to));
    setColor(15); // Reset
}

// Display process creation
void createProcessState(int pid) {
    setColor(11); // Cyan
    printf("P%d created -> State: NEW\n", pid);
    setColor(15);
}
