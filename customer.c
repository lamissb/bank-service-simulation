#include "shared.h"

void customerProcess(int id, int sem_id, struct shared_data *data) {
    // Wait for ticket machine
    sem_wait(sem_id, 2); // Lock the third semaphore (ticket dispenser)
    int ticket = data->ticket_number; // Take the current ticket number

    // Synchronize output
    sem_wait(sem_id, 1); // Lock the second semaphore (output)
    printf("Customer %d: Taking ticket number %d.\n", id, ticket);
    sem_signal(sem_id, 1); // Unlock the second semaphore

    data->ticket_number++; // Increment the ticket number for the next customer
    sem_signal(sem_id, 2); // Unlock the third semaphore

    // Find the employee whose TV matches the ticket number
    int employee_id = (ticket - 1) % NUM_EMPLOYEES; // Distribute customers evenly among employees
    int msg_id = data->employee_msg_ids[employee_id]; // Get message queue ID for the employee

    // Send ticket number to the employee
    struct msg_buffer msg;
    msg.msg_type = 1; // Message type for employee
    msg.customer_pid = getpid(); // Send customer's PID
    msg.ticket_number = ticket; // Send ticket number
    msgsnd(msg_id, &msg, sizeof(msg), 0);

    printf("Customer %d: Sent ticket number %d to employee %d.\n", id, ticket, employee_id + 1);

    // Wait to be served
    while (1) {
        sleep(1);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <customer_id> <sem_id> <shm_id>\n", argv[0]);
        exit(1);
    }

    int id = atoi(argv[1]);
    int sem_id = atoi(argv[2]);
    int shmid = atoi(argv[3]);

    struct shared_data *data = (struct shared_data *)shmat(shmid, NULL, 0);
    if (data == (void *)-1) {
        perror("shmat failed");
        exit(1);
    }

    customerProcess(id, sem_id, data);

    shmdt(data);
    return 0;
}