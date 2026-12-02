#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 10
#define NAME_LENGTH 50

typedef struct {
    char items[MAX_CUSTOMERS][NAME_LENGTH];
    int front;
    int rear;
    int count;
} Queue;

void initializeQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

int isFull(Queue *q) {
    return q->count == MAX_CUSTOMERS;
}

int isEmpty(Queue *q) {
    return q->count == 0;
}

void enqueue(Queue *q, const char *name) {
    if (isFull(q)) {
        printf("\nWarning: The queue is full! Maximum 10 customers allowed.\n");
        return;
    }
    q->rear = (q->rear + 1) % MAX_CUSTOMERS;
    strcpy(q->items[q->rear], name);
    q->count++;
    printf("\nCustomer '%s' has been added to the queue.\n", name);
}

int dequeue(Queue *q, char *removedName) {
    if (isEmpty(q)) {
        return 0;
    }
    strcpy(removedName, q->items[q->front]);
    q->front = (q->front + 1) % MAX_CUSTOMERS;
    q->count--;
    return 1;
}

void displayPendingCustomers(Queue q) {
    if (isEmpty(&q)) {
        printf("\nThere are no pending customers in the queue.\n");
        return;
    }

    char currentCustomer[NAME_LENGTH];
    int position = 1;

    printf("\n--- Pending Customers ---\n");
    while (!isEmpty(&q)) {
        dequeue(&q, currentCustomer);
        printf("%d. %s\n", position, currentCustomer);
        position++;
    }
    printf("-------------------------\n");
}

int main() {
    Queue bankQueue;
    initializeQueue(&bankQueue);

    int choice;
    char customerName[NAME_LENGTH];

    while (1) {
        printf("\n=== Cyprus Bank Queue System ===\n");
        printf("1. Customer entrance\n");
        printf("2. Customer exit\n");
        printf("3. Pending customers\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("\nInvalid input! Please enter a number between 1 and 4.\n");
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                if (isFull(&bankQueue)) {
                    printf("\nWarning: The queue is full! Cannot add more customers.\n");
                } else {
                    printf("Enter customer's name: ");
                    if (fgets(customerName, sizeof(customerName), stdin) != NULL) {
                        customerName[strcspn(customerName, "\n")] = '\0';
                        enqueue(&bankQueue, customerName);
                    }
                }
                break;

            case 2:
                if (dequeue(&bankQueue, customerName)) {
                    printf("\nNext customer in turn: %s\n", customerName);
                } else {
                    printf("\nWarning: The queue is empty! No customer to exit.\n");
                }
                break;

            case 3:
                displayPendingCustomers(bankQueue);
                break;

            case 4:
                printf("\nExiting the program. Goodbye!\n");
                return 0;

            default:
                printf("\nInvalid choice! Please select an option from 1 to 4.\n");
                break;
        }
    }

    return 0;
}