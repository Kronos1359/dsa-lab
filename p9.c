/*
9. Develop a Program in C for the following operationson Singly Circular Linked List (SCLL) with header nodes 
a. Represent and Evaluate a Polynomial P(x,y,z) = 6x2y2z-4yz5+3x3yz+2xy5z-2xyz3 
b. Find the sum of two polynomials POLY1(x,y,z) and POLY2(x,y,z) and store the result in 
POLYSUM(x,y,z). Support the program with appropriate functions for each of the above operations
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Term structure */
struct term
{
    int coeff;
    int px, py, pz;
};
typedef struct term TERM;

/* Node structure */
struct node
{
    TERM info;
    struct node *next;
};
typedef struct node* Node;

/* Create a node */
Node createNode(TERM t)
{
    Node temp = (Node)malloc(sizeof(struct node));
    temp->info = t;
    temp->next = temp;
    return temp;
}

/* Create header node */
Node createHeader()
{
    TERM t = {-1, -1, -1, -1};
    return createNode(t);
}

/* Insert term at end */
Node insertEnd(Node head, TERM t)
{
    Node temp = createNode(t);
    Node cur = head;

    while (cur->next != head)
        cur = cur->next;

    cur->next = temp;
    temp->next = head;
    return head;
}

/* Display polynomial */
void printPoly(Node head)
{
    Node cur = head->next;
    while (cur != head)
    {
        printf("%dx^%dy^%dz^%d", cur->info.coeff,
               cur->info.px, cur->info.py, cur->info.pz);
        cur = cur->next;
        if (cur != head)
            printf(" + ");
    }
    printf("\n");
}

/* Evaluate polynomial */
double evaluate(Node head, int x, int y, int z)
{
    Node cur = head->next;
    double sum = 0;

    while (cur != head)
    {
        TERM t = cur->info;
        sum += t.coeff * pow(x, t.px) * pow(y, t.py) * pow(z, t.pz);
        cur = cur->next;
    }
    return sum;
}

/* Compare powers */
int samePower(TERM a, TERM b)
{
    return (a.px == b.px && a.py == b.py && a.pz == b.pz);
}

/* Add two polynomials */
Node addPoly(Node p1, Node p2)
{
    Node sum = createHeader();
    Node t1 = p1->next, t2;

    while (t1 != p1)
    {
        int found = 0;
        t2 = p2->next;

        while (t2 != p2)
        {
            if (samePower(t1->info, t2->info))
            {
                TERM r;
                r.coeff = t1->info.coeff + t2->info.coeff;
                r.px = t1->info.px;
                r.py = t1->info.py;
                r.pz = t1->info.pz;
                sum = insertEnd(sum, r);
                found = 1;
                break;
            }
            t2 = t2->next;
        }
        if (!found)
            sum = insertEnd(sum, t1->info);

        t1 = t1->next;
    }

    /* Add remaining terms from p2 */
    t2 = p2->next;
    while (t2 != p2)
    {
        Node cur = sum->next;
        int found = 0;

        while (cur != sum)
        {
            if (samePower(cur->info, t2->info))
            {
                found = 1;
                break;
            }
            cur = cur->next;
        }
        if (!found)
            sum = insertEnd(sum, t2->info);

        t2 = t2->next;
    }

    return sum;
}

/* Main */
int main()
{
    Node poly1 = createHeader();
    Node poly2 = createHeader();
    Node polysum;
    TERM t;
    int n, x, y, z, ch;

    while (1)
    {
        printf("\nMENU");
        printf("\n1. Evaluate Polynomial");
        printf("\n2. Add Two Polynomials");
        printf("\n3. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            printf("Enter number of terms: ");
            scanf("%d", &n);
            poly1 = createHeader();

            for (int i = 0; i < n; i++)
            {
                printf("Enter coeff px py pz: ");
                scanf("%d%d%d%d", &t.coeff, &t.px, &t.py, &t.pz);
                poly1 = insertEnd(poly1, t);
            }

            printf("Polynomial: ");
            printPoly(poly1);

            printf("Enter x y z values: ");
            scanf("%d%d%d", &x, &y, &z);

            printf("Result = %.2lf\n", evaluate(poly1, x, y, z));
            break;

        case 2:
            printf("Enter number of terms in POLY2: ");
            scanf("%d", &n);
            poly2 = createHeader();

            for (int i = 0; i < n; i++)
            {
                printf("Enter coeff px py pz: ");
                scanf("%d%d%d%d", &t.coeff, &t.px, &t.py, &t.pz);
                poly2 = insertEnd(poly2, t);
            }

            polysum = addPoly(poly1, poly2);
            printf("Polynomial Sum: ");
            printPoly(polysum);
            break;

        case 3:
            exit(0);
        }
    }
    return 0;
}
