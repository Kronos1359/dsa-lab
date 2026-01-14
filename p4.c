/*
4. Develop a Program in C for converting an Infix Expression to Postfix Expression. Program 
should support for both parenthesized and free parenthesized expressions with the 
operators: +, -, *, /, % (Remainder), ^ (Power) and alphanumeric operands.
*/
#include <stdio.h>
#include <ctype.h>
#include <string.h>

char stack[100];
int top = -1;

/* Push into stack */
void push(char x)
{
    stack[++top] = x;
}

/* Pop from stack */
char pop()
{
    return stack[top--];
}

/* Incoming precedence */
int inper(char ch)
{
    switch (ch)
    {
        case '+':
        case '-': return 1;

        case '*':
        case '/':
        case '%': return 3;

        case '^': return 6;

        case '(': return 9;
        case '#': return -1;
    }
    return 0;
}

/* Stack precedence */
int stper(char ch)
{
    switch (ch)
    {
        case '+':
        case '-': return 2;

        case '*':
        case '/':
        case '%': return 4;

        case '^': return 5;

        case '(': return 0;
        case '#': return -1;
    }
    return 0;
}

/* Infix to Postfix conversion */
void convert(char *exprn, char *postfix)
{
    int i = 0, j = 0;
    char ch;

    push('#');        // stack bottom marker
    ch = exprn[i++];

    while (ch != '#')
    {
        if (isalnum(ch))   // operand
        {
            postfix[j++] = ch;
        }
        else if (ch == '(')
        {
            push(ch);
        }
        else if (ch == ')')
        {
            while (stack[top] != '(')
                postfix[j++] = pop();
            pop(); // remove '('
        }
        else    // operator
        {
            while (stper(stack[top]) >= inper(ch))
                postfix[j++] = pop();
            push(ch);
        }

        ch = exprn[i++];
    }

    while (stack[top] != '#')
        postfix[j++] = pop();

    postfix[j] = '\0';
}

int main()
{
    char exprn[50], postfix[50];

    printf("Enter infix expression: ");
    scanf("%s", exprn);

    strcat(exprn, "#");   // end marker

    convert(exprn, postfix);

    printf("Postfix expression: %s\n", postfix);

    return 0;
}
