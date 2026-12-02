# Bank Queue Management System (Circular Queue in C)

A console-based bank customer queue simulation implemented in **C** using a **Circular Queue** data structure (`FIFO` — First-In, First-Out).

## 🚀 Features
- **Customer Entrance (`Enqueue`):** Adds new customers to the queue up to the maximum capacity (`MAX_CUSTOMERS = 10`).
- **Customer Exit (`Dequeue`):** Serves and removes the next customer in line.
- **Pending Customers View:** Displays all waiting customers in order without altering the original queue state.
- **Overflow & Underflow Protection:** Handles full-queue warnings, empty-queue checks, and invalid menu inputs safely.

## 🛠️ How to Compile & Run
```bash
gcc bank_queue_system.c -o bank_queue
./bank_queue
