#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[50], author[50], status[10];
    float price;
};

void create(struct Book **b, int *n) {
    *b = realloc(*b, (*n + 1) * sizeof(struct Book));

    printf("Enter ID: ");
    scanf("%d", &(*b)[*n].id);

    printf("Enter Title: ");
    scanf(" %49[^\n]", (*b)[*n].title);

    printf("Enter Author: ");
    scanf(" %49[^\n]", (*b)[*n].author);

    printf("Enter Price: ");
    scanf("%f", &(*b)[*n].price);

    strcpy((*b)[*n].status, "Available");
    (*n)++;
}

void display(struct Book b[], int n) {
    int i;
    for(i=0; i<n; i++)
        printf("%d %s %s %.2f %s\n",
        b[i].id, b[i].title, b[i].author,
        b[i].price, b[i].status);
}

int search(struct Book b[], int n, int id) {
    int i;
    for(i=0; i<n; i++)
        if(b[i].id == id)
            return i;
    return -1;
}

void issueBook(struct Book b[], int n) {
    int id, i;
    printf("Enter Book ID: ");
    scanf("%d", &id);

    i = search(b,n,id);

    if(i == -1)
        printf("Book not found\n");
    else if(strcmp(b[i].status,"Issued") == 0)
        printf("Already issued\n");
    else {
        strcpy(b[i].status,"Issued");
        printf("Book issued\n");
    }
}

void returnBook(struct Book b[], int n) {
    int id, i;
    printf("Enter Book ID: ");
    scanf("%d", &id);

    i = search(b,n,id);

    if(i == -1)
        printf("Book not found\n");
    else if(strcmp(b[i].status,"Available") == 0)
        printf("Already available\n");
    else {
        strcpy(b[i].status,"Available");
        printf("Book returned\n");
    }
}

int main() {
    struct Book *b = NULL;
    int n=0, ch, id, i;

    do {
        printf("\n1.Add 2.Display 3.Search");
        printf(" 4.Issue 5.Return 6.Exit\n");
        scanf("%d",&ch);

        switch(ch) {
            case 1: create(&b,&n); break;
            case 2: display(b,n); break;

            case 3:
                printf("Enter Book ID: ");
                scanf("%d",&id);
                i=search(b,n,id);
                if(i==-1)
                    printf("Book not found\n");
                else
                    printf("%s %s %.2f %s\n",
                    b[i].title,b[i].author,
                    b[i].price,b[i].status);
                break;

            case 4: issueBook(b,n); break;
            case 5: returnBook(b,n); break;
        }
    } while(ch!=6);

    free(b);
    return 0;
}