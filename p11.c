/*
11. Develop a Program in C for the following operations on Graph(G) of Cities 
a. Create a Graph of N cities using Adjacency Matrix. 
b. Print all the nodes reachable from a given starting node in a digraph
   using DFS/BFS method
*/

#include <stdio.h>
#include <stdlib.h>

int a[10][10], n;

/* Create graph using adjacency matrix */
void createGraph()
{
    int i, j;
    printf("Enter number of cities: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for (i = 1; i <= n; i++)
    {
        for (j = 1; j <= n; j++)
        {
            scanf("%d", &a[i][j]);
        }
    }
}

/* BFS Reachability */
void bfs(int source)
{
    int q[10], front = 0, rear = 0;
    int visited[10], i, v;

    for (i = 1; i <= n; i++)
        visited[i] = 0;

    q[rear++] = source;
    visited[source] = 1;

    while (front < rear)
    {
        v = q[front++];

        for (i = 1; i <= n; i++)
        {
            if (a[v][i] == 1 && visited[i] == 0)
            {
                q[rear++] = i;
                visited[i] = 1;
            }
        }
    }

    printf("Reachable nodes from city %d using BFS: ", source);
    for (i = 1; i <= n; i++)
    {
        if (visited[i] == 1)
            printf("%d ", i);
    }
}

/* DFS utility function */
void dfs(int v, int visited[])
{
    int i;
    visited[v] = 1;

    for (i = 1; i <= n; i++)
    {
        if (a[v][i] == 1 && visited[i] == 0)
            dfs(i, visited);
    }
}

/* Main Function */
int main()
{
    int ch, source;
    int visited[10], i;

    while (1)
    {
        printf("\n\nMENU");
        printf("\n1. Create Graph");
        printf("\n2. BFS Reachability");
        printf("\n3. DFS Reachability");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            createGraph();
            break;

        case 2:
            printf("Enter starting city: ");
            scanf("%d", &source);
            bfs(source);
            break;

        case 3:
            for (i = 1; i <= n; i++)
                visited[i] = 0;

            printf("Enter starting city: ");
            scanf("%d", &source);

            dfs(source, visited);

            printf("Reachable nodes from city %d using DFS: ", source);
            for (i = 1; i <= n; i++)
            {
                if (visited[i] == 1)
                    printf("%d ", i);
            }
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice");
        }
    }

    return 0;
}
