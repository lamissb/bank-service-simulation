# Bank Queue Management System

A simple simulation of a bank queue system using Unix IPC mechanisms (shared memory, semaphores, and message queues).

## Overview

This project simulates a bank environment where customers take tickets and are served by employees. The system demonstrates inter-process communication and synchronization in a multi-process environment.

## System Components

- **Customers** (10 processes): Take ticket numbers and wait to be served
- **Employees** (4 processes): Serve customers based on ticket numbers
- **Ticket Machine** (1 process): Issues tickets to customers
- **Main Process**: Coordinates and manages all processes

## How It Works

1. The system initializes shared memory, semaphores, and message queues
2. Employee processes start and display their initial ticket numbers on TVs
3. The ticket machine process starts and waits for customers
4. After 10 seconds, customer processes are created
5. Each customer:
   - Takes a ticket number from the machine
   - Sends their ticket to the assigned employee via message queue
   - Waits to be served
6. Each employee:
   - Receives customer tickets from their message queue
   - Serves customers in order
   - Updates their TV display with the next ticket number

## IPC Mechanisms Used

- **Shared Memory**: Stores ticket numbers, employee TV displays, and message queue IDs
- **Semaphores**: Synchronizes access to the ticket machine and output
- **Message Queues**: Facilitates communication between customers and employees

## Building and Running

### Compilation

```bash
gcc -o main main.c
gcc -o customer customer.c
gcc -o employee employee.c
gcc -o machine_ticket machine_ticket.c
```

### Execution

```bash
./main
```

## File Structure

- `main.c` - Main process that creates and manages all other processes
- `customer.c` - Customer process implementation
- `employee.c` - Employee process implementation
- `machine_ticket.c` - Ticket machine process implementation
- `shared.h` - Shared header with data structures and helper functions

## Configuration

You can modify the following constants in `shared.h`:

- `NUM_EMPLOYEES` - Number of employee processes (default: 4)
- `NUM_CUSTOMERS` - Number of customer processes (default: 10)

## Requirements

- Unix-like operating system (Linux, macOS)
- GCC compiler
- POSIX IPC support

## Notes

- The system uses POSIX semaphores for synchronization
- Message queues are created dynamically for each employee
- The main process cleans up all IPC resources before terminating
- Customers are distributed evenly among employees using a round-robin approach
