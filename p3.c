/*
3. Develop a menu driven Program in C for the following operations on STACK of Integers 
(Array Implementation of Stack with maximum size MAX) 
a. Push an Element on to Stack 
b. Pop an Element from Stack 
c. Demonstrate how Stack can be used to check Palindrome 
d. Demonstrate Overflow and Underflow situations on Stack 
e. Display the status of Stack 
f. Exit 
Support the program with appropriate functions for each of the above operations.
*/
#include <stdio.h>
#include <string.h>
#define MAX 5

int stack[MAX];
int top = -1;

/* Function to check Overflow */
int isFull()
{
    return (top == MAX - 1);
}

/* Function to check Underflow */
int isEmpty()
{
    return (top == -1);
}

/* Push operation */
void push(int item)
{
    if (isFull())
    {
        printf("STACK OVERFLOW! Cannot push %d\n", item);
        return;
    }
    stack[++top] = item;
    printf("Element %d pushed into stack\n", item);
}

/* Pop operation */
void pop()
{
    if (isEmpty())
    {
        printf("STACK UNDERFLOW! Cannot pop\n");
        return;
    }
    printf("Popped element: %d\n", stack[top--]);
}

/* Display stack */
void display()
{
    if (isEmpty())
    {
        printf("Stack is empty\n");
        return;
    }

    printf("Stack elements:\n");
    for (int i = top; i >= 0; i--)
        printf("%d\n", stack[i]);
}

/* Palindrome check using stack */
void checkPalindrome()
{
    char str[50];
    char rev[50];
    int len, i;

    top = -1;  // reset stack

    printf("Enter a string: ");
    scanf("%s", str);

    len = strlen(str);

    /* Push characters onto stack */
    for (i = 0; i < len; i++)
        push(str[i]);

    /* Pop characters to reverse string */
    for (i = 0; i < len; i++)
        rev[i] = stack[top--];

    rev[i] = '\0';

    if (strcmp(str, rev) == 0)
        printf("The string is a PALINDROME\n");
    else
        printf("The string is NOT a palindrome\n");
}

/* Main function */
int main()
{
    int choice, item;

    do
    {
        printf("\n--- STACK MENU ---\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Palindrome Check\n");
        printf("4. Demonstrate Overflow\n");
        printf("5. Demonstrate Underflow\n");
        printf("6. Display Stack\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter element to push: ");
            scanf("%d", &item);
            push(item);
            break;

        case 2:
            pop();
            break;

        case 3:
            checkPalindrome();
            break;

        case 4:
            printf("Demonstrating Overflow:\n");
            for (int i = 1; i <= MAX + 1; i++)
                push(i);
            break;

        case 5:
            printf("Demonstrating Underflow:\n");
            while (!isEmpty())
                pop();
            pop();
            break;

        case 6:
            display();
            break;

        case 7:
            printf("Exiting program\n");
            break;

        default:
            printf("Invalid choice\n");
        }
    } while (choice != 7);

    return 0;
}
