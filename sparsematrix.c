#include <stdio.h>
#define MAX 50

typedef struct {
    int row,col,val;
} Term;

void read(Term s[]) {
    int r,c,x,k=1;
    printf("Enter total rows and columns: ");
    scanf("%d%d",&r,&c);
    s[0].row=r; s[0].col=c;

    printf("Enter the matrix elements:\n");
    for(int i=0;i<r;i++)
        for(int j=0;j<c;j++) {
            scanf("%d",&x);
            if(x) {
                s[k].row=i; s[k].col=j; s[k++].val=x;
            }
        }
    s[0].val=k-1;
}

void print(Term s[]) {
    printf("\nRow\tCol\tVal\n");
    for(int i=0;i<=s[0].val;i++)
        printf("%d\t%d\t%d\n",s[i].row,s[i].col,s[i].val);
}

void transpose(Term a[],Term t[]) {
    t[0].row=a[0].col; t[0].col=a[0].row;
    t[0].val=a[0].val;
    int k=1;

    for(int j=0;j<a[0].col;j++)
        for(int i=1;i<=a[0].val;i++)
            if(a[i].col==j) {
                t[k].row=a[i].col;
                t[k].col=a[i].row;
                t[k++].val=a[i].val;
            }
}

void add(Term a[],Term b[],Term s[]) {
    if(a[0].row!=b[0].row || a[0].col!=b[0].col) {
        printf("\nAddition not possible: Matrix dimensions do not match.\n");
        s[0].val=-1; return;
    }

    int i=1,j=1,k=1;
    s[0].row=a[0].row; s[0].col=a[0].col;

    while(i<=a[0].val && j<=b[0].val) {
        if(a[i].row<b[j].row || (a[i].row==b[j].row && a[i].col<b[j].col))
            s[k++]=a[i++];
        else if(b[j].row<a[i].row || (b[j].row==a[i].row && b[j].col<a[i].col))
            s[k++]=b[j++];
        else {
            s[k]=a[i];
            s[k++].val=a[i].val+b[j].val;
            if(s[k-1].val==0) k--;
            i++; j++;
        }
    }

    while(i<=a[0].val) s[k++]=a[i++];
    while(j<=b[0].val) s[k++]=b[j++];
    s[0].val=k-1;
}

int main() {
    Term A[MAX],B[MAX],S[MAX],T[MAX];

    printf("--- Matrix A ---\n");
    read(A); print(A);

    printf("\n--- Matrix B ---\n");
    read(B); print(B);

    printf("\n--- Transpose of Matrix A ---");
    transpose(A,T); print(T);

    printf("\n--- Transpose of Matrix B ---");
    transpose(B,T); print(T);

    printf("\n--- Addition (A + B) ---");
    add(A,B,S);
    if(S[0].val!=-1) print(S);

    return 0;
}