#include "shared.h"
#include <sys/wait.h>

int main() {
    pid_t pid;

    // Create shared memory
    int shmid = shmget(IPC_PRIVATE, sizeof(struct shared_data), 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget failed");
        exit(1);
    }

    struct shared_data *data = (struct shared_data *)shmat(shmid, NULL, 0);
    if (data == (void *)-1) {
        perror("shmat failed");
        exit(1);
    }

    // Initialize shared memory
    data->ticket_number = 1; // Start ticket numbers from 1
    for (int i = 0; i < NUM_EMPLOYEES; i++) {
        data->employee_tv[i] = i + 1; // Initialize employee TVs to unique ticket numbers
        data->employee_msg_ids[i] = msgget(IPC_PRIVATE, 0666 | IPC_CREAT); // Create message queue for each employee
        if (data->employee_msg_ids[i] == -1) {
            perror("msgget failed");
            exit(1);
        }
    }
    data->customers_waiting = 0; // No customers initially

    // Create semaphores
    int sem_id = semget(IPC_PRIVATE, 3, 0666 | IPC_CREAT); // Three semaphores
    if (sem_id == -1) {
        perror("semget failed");
        exit(1);
    }
    semctl(sem_id, 0, SETVAL, 1); // Initialize first semaphore (ticket machine) to 1
    semctl(sem_id, 1, SETVAL, 1); // Initialize second semaphore (output) to 1
    semctl(sem_id, 2, SETVAL, 1); // Initialize third semaphore (ticket dispenser) to 1

    // Create employees
    for (int i = 0; i < NUM_EMPLOYEES; i++) {
        pid = fork();
        if (pid < 0) {
            perror("Fork failed");
            exit(1);
        }
        if (pid == 0) {
            char id_str[10], shmid_str[10];
            snprintf(id_str, sizeof(id_str), "%d", i + 1);
            snprintf(shmid_str, sizeof(shmid_str), "%d", shmid);
            execl("./employee", "employee", id_str, shmid_str, NULL);
            perror("execl failed");
            exit(1);
        }
    }

    // Create ticket machine process
    pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }
    if (pid == 0) {
        char shmid_str[10];
        snprintf(shmid_str, sizeof(shmid_str), "%d", shmid);
        execl("./machine_ticket", "machine_ticket", shmid_str, NULL);
        perror("execl failed");
        exit(1);
    }

    // Wait for 30 seconds before creating customers
    sleep(10);

    // Create customers
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pid = fork();
        if (pid < 0) {
            perror("Fork failed");
            exit(1);
        }
        if (pid == 0) {
            char id_str[10], sem_id_str[10], shmid_str[10];
            snprintf(id_str, sizeof(id_str), "%d", i + 1);
            snprintf(sem_id_str, sizeof(sem_id_str), "%d", sem_id);
            snprintf(shmid_str, sizeof(shmid_str), "%d", shmid);
            execl("./customer", "customer", id_str, sem_id_str, shmid_str, NULL);
            perror("execl failed");
            exit(1);
        }
    }

    // Parent process waits for all child processes to finish
    for (int i = 0; i < NUM_EMPLOYEES + NUM_CUSTOMERS + 1; i++) {
        wait(NULL);
    }

    // Cleanup
    shmdt(data);
    shmctl(shmid, IPC_RMID, NULL);
    semctl(sem_id, 0, IPC_RMID);

    printf("Bank: All processes have finished. Closing bank.\n");
    return 0;
}