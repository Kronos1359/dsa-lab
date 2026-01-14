/*
2. Develop a Program in C for the following operations on Strings. 
a. Read a main String (STR), a Pattern String (PAT) and a Replace String (REP) 
b. Perform Pattern Matching Operation: Find and Replace all occurrences of PAT in STR 
with REP if PAT exists in STR. Report suitable messages in case PAT does not exist in 
STR 
Support the program with functions for each of the above operations. Don't use Built-in functions.
*/
#include <stdio.h>

void read(char *s)
{
    scanf(" %[^\n]", s);
}

void strcopy(char *dest, char *src)
{
    int i;
    for (i = 0; src[i] != '\0'; i++)
        dest[i] = src[i];
    dest[i] = '\0';
}

int matchnreplace(char *str, char *pat, char *rep)
{
    char ans[200];
    int i = 0, j = 0, k;
    int flag = 0;

    while (str[i] != '\0')
    {
        int m = i;
        int n = 0;

        while (str[m] == pat[n] && pat[n] != '\0')
        {
            m++;
            n++;
        }

        if (pat[n] == '\0')
        {
            flag = 1;
            for (k = 0; rep[k] != '\0'; k++)
                ans[j++] = rep[k];
            i = m;
        }
        else
        {
            ans[j++] = str[i++];
        }
    }

    ans[j] = '\0';
    strcopy(str, ans);
    return flag;
}

int main()
{
    char str[100], pat[20], rep[20];
    int flag;

    printf("Enter the main string:\n");
    read(str);

    printf("Enter the pattern string:\n");
    read(pat);

    printf("Enter the replace string:\n");
    read(rep);

    flag = matchnreplace(str, pat, rep);

    if (flag)
        printf("Pattern found and replaced.\nResulting string: %s\n", str);
    else
        printf("Pattern not found.\n");

    return 0;
}
