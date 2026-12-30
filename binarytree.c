#include <stdio.h>
#include <stdlib.h>
#define MAX 50

struct node {
    int data;
    struct node *left, *right;
};

struct node *root = NULL, *nodes[MAX];
int count = 0;

void insertKey(int key) {
    struct node *p = malloc(sizeof(struct node));
    p->data = key;
    p->left = p->right = NULL;

    if (count == 0)
        root = p;
    else {
        struct node *parent = nodes[(count - 1) / 2];
        if (count % 2)
            parent->left = p;
        else
            parent->right = p;
    }
    nodes[count++] = p;
}

void freeTree(struct node *p) {
    if (p) {
        freeTree(p->left);
        freeTree(p->right);
        free(p);
    }
}

void createTree() {
    int n, i, key;

    if (root) {
        freeTree(root);
        root = NULL;
        count = 0;
    }

    printf("Enter the number of keys (max %d): ", MAX);
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of keys!\n");
        return;
    }

    printf("Enter %d keys in level order:\n", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &key);
        insertKey(key);
    }

    printf("Binary tree created successfully.\n");
}

void preorder(struct node *p) {
    if (p) {
        printf("%d ", p->data);
        preorder(p->left);
        preorder(p->right);
    }
}

void inorder(struct node *p) {
    if (p) {
        inorder(p->left);
        printf("%d ", p->data);
        inorder(p->right);
    }
}

void postorder(struct node *p) {
    if (p) {
        postorder(p->left);
        postorder(p->right);
        printf("%d ", p->data);
    }
}

int main() {
    int ch;

    while (1) {
        printf("\n===== BINARY TREE MENU =====\n");
        printf("1. Create Binary Tree\n");
        printf("2. Display Preorder Traversal\n");
        printf("3. Display Inorder Traversal\n");
        printf("4. Display Postorder Traversal\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: createTree(); break;

            case 2:
                if (!root)
                    printf("Tree is empty. Create the tree first.\n");
                else {
                    printf("Preorder traversal : ");
                    preorder(root);
                    printf("\n");
                }
                break;

            case 3:
                if (!root)
                    printf("Tree is empty. Create the tree first.\n");
                else {
                    printf("Inorder traversal : ");
                    inorder(root);
                    printf("\n");
                }
                break;

            case 4:
                if (!root)
                    printf("Tree is empty. Create the tree first.\n");
                else {
                    printf("Postorder traversal: ");
                    postorder(root);
                    printf("\n");
                }
                break;

            case 5:
                printf("Exiting program. \n");
                return 0;

            default:
                printf("Invalid choice! Please enter 1 to 5.\n");
        }
    }
}