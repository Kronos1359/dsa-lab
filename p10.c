/*
10. Develop a menu driven Program in C for the following operations on Binary Search Tree 
(BST) of Integers . 
a. Create a BST of N Integers: 6, 9, 5, 2, 8, 15, 24, 14, 7, 8, 5, 2 
b. Traverse the BST in Inorder, Preorder and Post Order 
c. Search the BST for a given element (KEY) and report the appropriate message 
d. Exit
*/
#include <stdio.h>
#include <stdlib.h>

/* BST Node */
struct node
{
    int data;
    struct node *left;
    struct node *right;
};
typedef struct node* Node;

/* Create new node */
Node newNode(int item)
{
    Node temp = (Node)malloc(sizeof(struct node));
    temp->data = item;
    temp->left = temp->right = NULL;
    return temp;
}

/* Insert into BST (ignores duplicates) */
Node insert(Node root, int key)
{
    if (root == NULL)
        return newNode(key);

    if (key < root->data)
        root->left = insert(root->left, key);
    else if (key > root->data)
        root->right = insert(root->right, key);

    return root;
}

/* Search in BST */
int search(Node root, int key)
{
    if (root == NULL)
        return 0;

    if (root->data == key)
        return 1;

    if (key < root->data)
        return search(root->left, key);
    else
        return search(root->right, key);
}

/* Traversals */
void inorder(Node root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void preorder(Node root)
{
    if (root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Node root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

/* Main */
int main()
{
    Node root = NULL;
    int ch, ch1, key;

    /* Given elements */
    int arr[] = {6, 9, 5, 2, 8, 15, 24, 14, 7, 8, 5, 2};
    int n = 12;

    /* Create BST */
    for (int i = 0; i < n; i++)
        root = insert(root, arr[i]);

    while (1)
    {
        printf("\n\nMENU");
        printf("\n1. Insert Node");
        printf("\n2. Traversals");
        printf("\n3. Search");
        printf("\n4. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            printf("Enter element to insert: ");
            scanf("%d", &key);
            root = insert(root, key);
            break;

        case 2:
            printf("\n1. Preorder");
            printf("\n2. Inorder");
            printf("\n3. Postorder");
            printf("\nEnter traversal choice: ");
            scanf("%d", &ch1);

            if (ch1 == 1)
            {
                printf("Preorder: ");
                preorder(root);
            }
            else if (ch1 == 2)
            {
                printf("Inorder: ");
                inorder(root);
            }
            else if (ch1 == 3)
            {
                printf("Postorder: ");
                postorder(root);
            }
            else
                printf("Invalid traversal choice");
            break;

        case 3:
            printf("Enter key to search: ");
            scanf("%d", &key);
            if (search(root, key))
                printf("Key FOUND in BST");
            else
                printf("Key NOT FOUND in BST");
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice");
        }
    }
}
