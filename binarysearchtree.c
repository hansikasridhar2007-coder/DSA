#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct BSTNode {
    int key;
    char info[100];
    struct BSTNode *left,*right;
} BSTNode;

BSTNode* create(int k,char s[]) {
    BSTNode *n=malloc(sizeof(BSTNode));
    n->key=k;
    strcpy(n->info,s);
    n->left=n->right=NULL;
    return n;
}

BSTNode* insert(BSTNode *r,int k,char s[]) {
    if(!r) {
        printf("Inserted node with Key %d successfully.\n",k);
        return create(k,s);
    }
    if(k<r->key) r->left=insert(r->left,k,s);
    else if(k>r->key) r->right=insert(r->right,k,s);
    else printf("Duplicate key! Key %d already exists. Skipping insertion.\n",k);
    return r;
}

void inorder(BSTNode *r) {
    if(r) {
        inorder(r->left);
        printf("%-10d %-35s\n",r->key,r->info);
        inorder(r->right);
    }
}

void preorder(BSTNode *r) {
    if(r) {
        printf("%-10d %-35s\n",r->key,r->info);
        preorder(r->left);
        preorder(r->right);
    }
}

BSTNode* search(BSTNode *r,int k) {
    if(!r || r->key==k) return r;
    return k<r->key ? search(r->left,k) : search(r->right,k);
}

void freeTree(BSTNode *r) {
    if(r) {
        freeTree(r->left);
        freeTree(r->right);
        free(r);
    }
}

int main() {
    BSTNode *root=NULL,*res;
    int ch,k;
    char info[100];

    while(1) {
        printf("\n======= HIERARCHICAL DATA MANAGER (BST) =======\n");
        printf("1. Insert Information\n2. Inorder Traversal (Sorted Display)\n");
        printf("3. Preorder Traversal (Hierarchical Order)\n");
        printf("4. Quick Search by Key\n5. Exit\n");
        printf("Enter your choice (1-5): ");

        if(scanf("%d",&ch)!=1) {
            printf("Invalid input! Exiting.\n");
            break;
        }

        switch(ch) {
            case 1:
                printf("Enter numeric key (e.g., Department/Unit ID): ");
                scanf("%d",&k);
                printf("Enter Information/Label: ");
                scanf(" %[^\n]",info);
                root=insert(root,k,info);
                break;

            case 2:
            case 3:
                if(!root) printf("\nTree is empty! No records to display.\n");
                else {
                    printf("\n%-10s %-35s\n","Key","Information");
                    printf("---------------------------------------------\n");
                    if(ch==2) inorder(root);
                    else preorder(root);
                }
                break;

            case 4:
                if(!root) printf("\nTree is empty!\n");
                else {
                    printf("Enter numeric key to search: ");
                    scanf("%d",&k);
                    res=search(root,k);
                    if(res) {
                        printf("\nRecord Found!\n");
                        printf("Key        : %d\n",res->key);
                        printf("Information: %s\n",res->info);
                    }
                    else printf("\nRecord with Key %d not found.\n",k);
                }
                break;

            case 5:
                freeTree(root);
                printf("Exiting Hierarchical Manager. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Choose between 1 and 5.\n");
        }
    }

    freeTree(root);
    return 0;
}