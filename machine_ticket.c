#include "shared.h"

void machineTicketProcess(struct shared_data *data) {
    printf("Ticket Machine: Ready to issue tickets.\n");

    while (1) {
        if (data->customers_waiting) {
            // Generate a new ticket number
            data->ticket_number++;
            printf("Ticket Machine: Issued ticket number %d.\n", data->ticket_number);
            sleep(1); // Simulate time between issuing tickets
        } else {
            printf("Ticket Machine: No customers waiting. Idle.\n");
            sleep(1); // Wait for customers
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <shm_id>\n", argv[0]);
        exit(1);
    }

    int shmid = atoi(argv[1]);
    struct shared_data *data = (struct shared_data *)shmat(shmid, NULL, 0);

    machineTicketProcess(data);

    shmdt(data);
    return 0;
}