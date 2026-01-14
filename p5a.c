/*
5. Develop a Program in C for the following Stack Applications 
a. Evaluation of Suffix expression with single digit operands and operators: +, -, *, /, %,^ 
*/
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

int stack[100];
int top = -1;

/* Push into stack */
void push(int ele)
{
    stack[++top] = ele;
}

/* Pop from stack */
int pop()
{
    return stack[top--];
}

/* Compute operation */
void compute(int op1, char op, int op2)
{
    switch (op)
    {
    case '+': push(op1 + op2); break;
    case '-': push(op1 - op2); break;
    case '*': push(op1 * op2); break;
    case '/':
        if (op2 == 0)
        {
            printf("Divide by zero error\n");
            exit(0);
        }
        push(op1 / op2);
        break;
    case '%':
        if (op2 == 0)
        {
            printf("Modulo by zero error\n");
            exit(0);
        }
        push(op1 % op2);
        break;
    case '^':
        push((int)pow(op1, op2));
        break;
    }
}

/* Evaluate postfix expression */
int evaluate(char expr[])
{
    int i = 0;
    char ch;
    int op1, op2;

    while ((ch = expr[i++]) != '#')
    {
        if (isdigit(ch))
        {
            push(ch - '0');
        }
        else
        {
            op2 = pop();
            op1 = pop();
            compute(op1, ch, op2);
        }
    }
    return pop();
}

int main()
{
    char expr[20];

    printf("Enter postfix expression: ");
    scanf("%s", expr);

    strcat(expr, "#");

    printf("Result = %d\n", evaluate(expr));
    return 0;
}
