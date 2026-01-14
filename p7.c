/*
7. Develop a menu driven Program in C for the following operations on Singly Linked List (SLL) 
of Student Data with the fields: USN, Name, Programme, Sem, PhNo 
a. Create a SLL of N Students Data by using front insertion. 
b. Display the status of SLL and count the number of nodes in it 
c. Perform Insertion / Deletion at End of SLL 
d. Perform Insertion / Deletion at Front of SLL(Demonstration of stack) 
e. Exit 
*/
#include <stdio.h>
#include <stdlib.h>

/* Student structure */
struct student
{
    char USN[10];
    char Name[20];
    char Branch[15];
    char Sem[3];
    char PhNo[10];
};
typedef struct student STU;

/* Node structure */
struct node
{
    STU info;
    struct node *link;
};
typedef struct node* Node;

/* Read student data */
STU GetData()
{
    STU temp;

    printf("Enter USN: ");
    scanf("%s", temp.USN);

    printf("Enter Name: ");
    scanf("%s", temp.Name);

    printf("Enter Branch: ");
    scanf("%s", temp.Branch);

    printf("Enter Semester: ");
    scanf("%s", temp.Sem);

    printf("Enter Phone Number: ");
    scanf("%s", temp.PhNo);

    return temp;
}

/* Display one student record */
void displayRec(STU ele)
{
    printf("%s\t%s\t%s\t%s\t%s\n",
           ele.USN, ele.Name, ele.Branch, ele.Sem, ele.PhNo);
}

/* Create a new node */
Node Create(STU ele)
{
    Node temp = (Node)malloc(sizeof(struct node));
    temp->info = ele;
    temp->link = NULL;
    return temp;
}

/* Front insertion */
Node Finsert(Node head, STU ele)
{
    Node temp = Create(ele);
    temp->link = head;
    return temp;
}

/* End insertion */
Node Einsert(Node head, STU ele)
{
    Node temp = Create(ele);
    Node cur;

    if (head == NULL)
        return temp;

    cur = head;
    while (cur->link != NULL)
        cur = cur->link;

    cur->link = temp;
    return head;
}

/* Display list */
void display(Node head)
{
    Node temp = head;

    if (temp == NULL)
    {
        printf("\nList is empty\n");
        return;
    }

    printf("\nUSN\tName\tBranch\tSem\tPhNo\n");
    while (temp != NULL)
    {
        displayRec(temp->info);
        temp = temp->link;
    }
}

/* Count nodes */
int Count(Node head)
{
    int cnt = 0;
    while (head != NULL)
    {
        cnt++;
        head = head->link;
    }
    return cnt;
}

/* Front deletion */
Node Fdelete(Node head)
{
    Node temp;

    if (head == NULL)
    {
        printf("\nList is empty\n");
        return NULL;
    }

    temp = head;
    printf("\nDeleted Element:\n");
    displayRec(temp->info);

    head = head->link;
    free(temp);
    return head;
}

/* End deletion */
Node Edelete(Node head)
{
    Node temp, prev;

    if (head == NULL)
    {
        printf("\nList is empty\n");
        return NULL;
    }

    if (head->link == NULL)
    {
        printf("\nDeleted Element:\n");
        displayRec(head->info);
        free(head);
        return NULL;
    }

    prev = NULL;
    temp = head;

    while (temp->link != NULL)
    {
        prev = temp;
        temp = temp->link;
    }

    printf("\nDeleted Element:\n");
    displayRec(temp->info);

    prev->link = NULL;
    free(temp);
    return head;
}

/* Main function */
int main()
{
    Node head = NULL;
    STU ele;
    int ch;

    while (1)
    {
        printf("\n\nMENU");
        printf("\n1. Front Insert");
        printf("\n2. End Insert");
        printf("\n3. Front Delete");
        printf("\n4. End Delete");
        printf("\n5. Display");
        printf("\n6. Count Nodes");
        printf("\n7. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            ele = GetData();
            head = Finsert(head, ele);
            break;

        case 2:
            ele = GetData();
            head = Einsert(head, ele);
            break;

        case 3:
            head = Fdelete(head); 
            break;

        case 4:
            head = Edelete(head);
            break;

        case 5:
            display(head);
            break;

        case 6:
            printf("\nNumber of nodes = %d\n", Count(head));
            break;

        case 7:
            exit(0);

        default:
            printf("\nInvalid choice\n");
        }
    }
}

