#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
};

struct node* create(int value)
{
    struct node *newnode;
    newnode = (struct node*)malloc(sizeof(struct node));

    newnode->data = value;
    newnode->left = NULL;
    newnode->right = NULL;

    return newnode;
}

struct node* insert(struct node *root, int value)
{
    if (root == NULL)
        return create(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

void search(struct node *root, int key)
{
    if (root == NULL)
    {
        printf("Element not found\n");
        return;
    }

    if (root->data == key)
        printf("Element found\n");

    else if (key < root->data)
        search(root->left, key);

    else
        search(root->right, key);
}

struct node* findmin(struct node *root)
{
    while(root->left != NULL)
        root = root->left;

    return root;
}

struct node* delete(struct node *root, int key)
{
    if (root == NULL)
        return root;

    if (key < root->data)
        root->left = delete(root->left, key);

    else if (key > root->data)
        root->right = delete(root->right, key);

    else
    {
        if (root->left == NULL)
            return root->right;

        else if (root->right == NULL)
            return root->left;

        struct node *temp = findmin(root->right);

        root->data = temp->data;

        root->right = delete(root->right, temp->data);
    }

    return root;
}

void inorder(struct node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int main()
{
    struct node *root = NULL;
    int choice, value;

    while(1)
    {
        printf("\n1.Insert\n2.Delete\n3.Search\n4.Inorder\n5.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                root = insert(root, value);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                root = delete(root, value);
                break;

            case 3:
                printf("Enter value: ");
                scanf("%d", &value);
                search(root, value);
                break;

            case 4:
                printf("Inorder traversal: ");
                inorder(root);
                printf("\n");
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
