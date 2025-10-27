#ifndef STATE_H
#define STATE_H

typedef enum {
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
} ProcessState;

const char* getStateName(ProcessState state);
void changeState(int pid, ProcessState from, ProcessState to);
void createProcessState(int pid);

#endif
