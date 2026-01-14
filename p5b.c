/*
b. Solving Tower of Hanoi problem with n disks. 
*/
#include <stdio.h>

/* Function to solve Tower of Hanoi */
void toh(int n, char fromPeg, char toPeg, char auxPeg)
{
    if (n == 1)
    {
        printf("Move disk 1 from peg %c to peg %c\n", fromPeg, toPeg);
        return;
    }

    toh(n - 1, fromPeg, auxPeg, toPeg);
    printf("Move disk %d from peg %c to peg %c\n", n, fromPeg, toPeg);
    toh(n - 1, auxPeg, toPeg, fromPeg);
}

int main()
{
    int n;

    printf("Enter the number of disks: ");
    scanf("%d", &n);

    printf("The sequence of moves involved in Tower of Hanoi are:\n");
    toh(n, 'A', 'C', 'B');

    return 0;
}
