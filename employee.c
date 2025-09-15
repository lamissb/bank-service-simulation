#include "shared.h"

void employeeProcess(int id, struct shared_data *data) {
    int msg_id = data->employee_msg_ids[id - 1]; // Get message queue ID for this employee
    printf("Employee %d: Ready to serve customers. TV shows ticket number %d.\n", id, data->employee_tv[id - 1]);

    while (1) {
        struct msg_buffer msg;
        if (msgrcv(msg_id, &msg, sizeof(msg), 1, 0) > 0) {
            printf("Employee %d: Serving customer with ticket number %d.\n", id, msg.ticket_number);
            sleep(2); // Simulate serving time
            printf("Employee %d: Finished serving ticket number %d. TV now shows ticket number %d.\n", id, msg.ticket_number, msg.ticket_number + 1);
            data->employee_tv[id - 1] = msg.ticket_number + 1; // Update TV to the next ticket
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <employee_id> <shm_id>\n", argv[0]);
        exit(1);
    }

    int id = atoi(argv[1]);
    int shmid = atoi(argv[2]);

    struct shared_data *data = (struct shared_data *)shmat(shmid, NULL, 0);
    if (data == (void *)-1) {
        perror("shmat failed");
        exit(1);
    }

    employeeProcess(id, data);

    shmdt(data);
    return 0;
}