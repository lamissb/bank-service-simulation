#ifndef SHARED_H
#define SHARED_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/msg.h>
#include <signal.h>

#define NUM_EMPLOYEES 4
#define NUM_CUSTOMERS 10

// Structure for shared memory
struct shared_data {
    int ticket_number; // Current ticket number
    int employee_tv[NUM_EMPLOYEES]; // TVs for each employee
    int customers_waiting; // Flag to indicate if customers are waiting
    int employee_msg_ids[NUM_EMPLOYEES]; // Message queue IDs for each employee
};

// Structure for message queue (customer to employee)
struct msg_buffer {
    long msg_type; // Message type (always 1 for employee)
    int customer_pid; // Customer PID
    int ticket_number; // Customer's ticket number
};

// Semaphore functions
void sem_wait(int sem_id, int sem_num) {
    struct sembuf sb = {sem_num, -1, 0};
    semop(sem_id, &sb, 1);
}

void sem_signal(int sem_id, int sem_num) {
    struct sembuf sb = {sem_num, 1, 0};
    semop(sem_id, &sb, 1);
}

#endif // SHARED_H