#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int stack[MAX], top = -1;

void push(int x) {
    if(top == MAX-1)
        printf("Stack Overflow!\n", x);
    else {
        stack[++top] = x;
        printf("%d pushed to stack.\n", x);
    }
}

int pop() {
    if(top == -1) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack[top--];
}

void display() {
    if(top == -1)
        printf("Stack is empty.\n");
    else {
        printf("Stack elements are: ");
        for(int i=top; i>=0; i--)
            printf("%d ", stack[i]);
        printf("\n");
    }
}

void isOverflow() {
    if(top == MAX-1)
        printf("Overflow occurs! Stack is full.\n");
    else
        printf("No overflow.\n");
}

void isUnderflow() {
    if(top == -1)
        printf("Underflow occurs! Stack is empty.\n");
    else
        printf("No underflow.\n");
}

int main() {
    int ch, x;

    while(1) {
        printf("\n---- STACK MENU ----\n");
        printf("1. Push an Element\n");
        printf("2. Pop an Element\n");
        printf("3. Demonstrate Overflow / Underflow\n");
        printf("4. Display Stack\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch(ch) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &x);
                push(x);
                break;

            case 2:
                x = pop();
                if(x != -1)
                    printf("Popped Element: %d\n", x);
                break;

            case 3:
                isOverflow();
                isUnderflow();
                break;

            case 4:
                display();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}