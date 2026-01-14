/*
6. Develop a menu driven Program in C for the following operations on Circular QUEUE of 
Characters (Array Implementation of Queue with maximum size MAX) 
a. Insert an Element on to Circular QUEUE 
b. Delete an Element from Circular QUEUE 
c. Demonstrate Overflow and Underflow situations on Circular QUEUE 
d. Display the status of Circular QUEUE 
e. Exit 
Support the program with appropriate functions for each of the above operations 
*/
#include <stdio.h>
#include <stdlib.h>
#define SIZE 5

int queue[SIZE];
int front = -1, rear = -1;

/* Function to check overflow */
int isOverflow() {
    if ((front == 0 && rear == SIZE - 1) || (front == rear + 1))
        return 1;
    return 0;
}

/* Function to check underflow */
int isUnderflow() {
    if (front == -1)
        return 1;
    return 0;
}

/* Insert operation */
void insert(int value) {
    if (isOverflow()) {
        printf("Queue is full (Overflow)\n");
        return;
    }

    if (front == -1)
        front = rear = 0;
    else
        rear = (rear + 1) % SIZE;

    queue[rear] = value;
    printf("Inserted %d successfully\n", value);
}

/* Delete operation */
void delete() {
    if (isUnderflow()) {
        printf("Queue is empty (Underflow)\n");
        return;
    }

    printf("Deleted element: %d\n", queue[front]);

    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % SIZE;
}

/* Display operation */
void display() {
    if (isUnderflow()) {
        printf("Queue is empty\n");
        return;
    }

    int i = front;
    printf("Circular Queue elements: ");
    while (1) {
        printf("%d ", queue[i]);
        if (i == rear)
            break;
        i = (i + 1) % SIZE;
    }
    printf("\n");
}

/* Main function */
int main() {
    int choice, value;

    while (1) {
        printf("\nEnter choice:\n");
        printf("1.Insert\n2.Delete\n3.Display\n4.Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                insert(value);
                break;

            case 2:
                delete();
                break;

            case 3:
                display();
                break;

            default:
                exit(0);
        }
    }
    return 0;
}
