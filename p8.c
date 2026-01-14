/*
8. Develop a menu driven Program in C for the following operations on Doubly Linked List 
(DLL) of Employee Data with the fields: SSN, Name, Dept, Designation,Sal, PhNo 
a. Create a DLL of N Employees Data by using end insertion. 
b. Display the status of DLL and count the number of nodes in it 
c. Perform Insertion and Deletion at End of DLL 
d. Perform Insertion and Deletion at Front of DLL 
e. Demonstrate how this DLL can be used as Double Ended Queue. 
f. Exit
*/
#include <stdio.h>
#include <stdlib.h>

/* Employee structure */
struct Employee
{
    char SSN[10];
    char Name[20];
    char Dept[15];
    char Des[15];
    char Sal[10];
    char PhNo[12];
};
typedef struct Employee EMP;

/* DLL Node */
struct node
{
    EMP info;
    struct node *lptr;
    struct node *rptr;
};
typedef struct node* Node;

/* Global head and tail pointers */
Node head = NULL, tail = NULL;

/* Read employee record */
EMP GetRec()
{
    EMP temp;

    printf("Enter SSN: ");
    scanf("%s", temp.SSN);

    printf("Enter Name: ");
    scanf("%s", temp.Name);

    printf("Enter Department: ");
    scanf("%s", temp.Dept);

    printf("Enter Designation: ");
    scanf("%s", temp.Des);

    printf("Enter Salary: ");
    scanf("%s", temp.Sal);

    printf("Enter Phone Number: ");
    scanf("%s", temp.PhNo);

    return temp;
}

/* Display one employee record */
void DispRec(EMP temp)
{
    printf("%s\t%s\t%s\t%s\t%s\t%s\n",
           temp.SSN, temp.Name, temp.Dept,
           temp.Des, temp.Sal, temp.PhNo);
}

/* Create a new node */
Node Create(EMP ele)
{
    Node temp = (Node)malloc(sizeof(struct node));
    temp->info = ele;
    temp->lptr = NULL;
    temp->rptr = NULL;
    return temp;
}

/* Insert at front (head) */
void Finsert(EMP ele)
{
    Node temp = Create(ele);

    if (head == NULL)
    {
        head = tail = temp;
    }
    else
    {
        temp->rptr = head;
        head->lptr = temp;
        head = temp;
    }
}

/* Insert at end (tail) */
void Einsert(EMP ele)
{
    Node temp = Create(ele);

    if (tail == NULL)
    {
        head = tail = temp;
    }
    else
    {
        tail->rptr = temp;
        temp->lptr = tail;
        tail = temp;
    }
}

/* Delete from front (head) */
void Fdelete()
{
    Node temp;

    if (head == NULL)
    {
        printf("\nDeque is empty\n");
        return;
    }

    temp = head;
    printf("\nDeleted Employee Record:\n");
    DispRec(temp->info);

    head = head->rptr;

    if (head != NULL)
        head->lptr = NULL;
    else
        tail = NULL;

    free(temp);
}

/* Delete from end (tail) */
void Edelete()
{
    Node temp;

    if (tail == NULL)
    {
        printf("\nDeque is empty\n");
        return;
    }

    temp = tail;
    printf("\nDeleted Employee Record:\n");
    DispRec(temp->info);

    tail = tail->lptr;

    if (tail != NULL)
        tail->rptr = NULL;
    else
        head = NULL;

    free(temp);
}

/* Display DLL and count nodes */
void display()
{
    Node temp = head;
    int count = 0;

    if (temp == NULL)
    {
        printf("\nList is empty\n");
        return;
    }

    printf("\nSSN\tName\tDept\tDesg\tSal\tPhone\n");
    while (temp != NULL)
    {
        DispRec(temp->info);
        temp = temp->rptr;
        count++;
    }

    printf("\nTotal number of nodes = %d\n", count);
}

/* Main function */
int main()
{
    EMP ele;
    int ch;

    while (1)
    {
        printf("\n\nMENU – DLL as Double Ended Queue");
        printf("\n1. Insert Front");
        printf("\n2. Insert End");
        printf("\n3. Delete Front");
        printf("\n4. Delete End");
        printf("\n5. Display");
        printf("\n6. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            ele = GetRec();
            Finsert(ele);
            break;

        case 2:
            ele = GetRec();
            Einsert(ele);
            break;

        case 3:
            Fdelete();
            break;

        case 4:
            Edelete();
            break;

        case 5:
            display();
            break;

        case 6:
            exit(0);

        default:
            printf("\nInvalid choice\n");
        }
    }
}
