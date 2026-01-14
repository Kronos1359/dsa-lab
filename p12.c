/*
12. Given a File of N employee records with a set K of Keys (4-digit) which uniquely determine 
the records in file F. Assume that file F is maintained in memory by a Hash Table (HT) of m 
memory locations with L as the set of memory addresses (2-digit) of locations in HT. Let the keys 
in K and addresses in L are Integers. Develop a Program in C that uses Hash function H: 
K →L as H(K)=K mod m (remainder method), and implement hashing 
technique to map a given key K to the address space L. Resolve the collision (if any) using linear 
probing. 
*/
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

/* Hash function */
int hash(int key)
{
    return key % MAX;
}

/* Insert using Linear Probing */
void insert(int ht[], int key)
{
    int index = hash(key);
    int start = index;

    while (ht[index] != -1)
    {
        index = (index + 1) % MAX;
        if (index == start)
        {
            printf("\nHash table is full!\n");
            return;
        }
    }
    ht[index] = key;
}

/* Display hash table */
void display(int ht[])
{
    int i;
    printf("\nHash Table Contents:\n");
    printf("Index\tEmployee ID\n");
    printf("---------------------\n");
    for (i = 0; i < MAX; i++)
        printf("%d\t%d\n", i, ht[i]);
}

int main()
{
    int ht[MAX], key, n, i;

    for (i = 0; i < MAX; i++)
        ht[i] = -1;

    printf("Enter number of employee records: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter 4-digit Employee ID: ");
        scanf("%d", &key);
        insert(ht, key);
    }

    display(ht);
    return 0;
}
