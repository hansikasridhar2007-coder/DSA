#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX 100

char expr[MAX],postfix[MAX],st[MAX];
int top=-1;

int prec(char c) {
    if(c=='^') return 3;
    if(c=='*'||c=='/'||c=='%') return 2;
    if(c=='+'||c=='-') return 1;
    return 0;
}

int match(char a,char b) {
    return (a=='('&&b==')')||(a=='{'&&b=='}')||(a=='['&&b==']');
}

int validate() {
    char b[MAX],c;
    int t=-1,e=1;

    if(!expr[0]) return 0;

    for(int i=0;expr[i];i++) {
        c=expr[i];
        if(isalnum(c)) {
            if(!e) return 0;
            e=0;
        }
        else if(c=='('||c=='{'||c=='[') {
            if(!e) return 0;
            b[++t]=c;
        }
        else if(c==')'||c=='}'||c==']') {
            if(e||t<0||!match(b[t--],c)) return 0;
        }
        else if(strchr("+-*/%^",c)) {
            if(e) return 0;
            e=1;
        }
        else return 0;
    }
    return !e&&t==-1;
}

void convert() {
    int k=0;
    char c;
    top=-1;

    for(int i=0;expr[i];i++) {
        c=expr[i];
        if(isalnum(c)) postfix[k++]=c;
        else if(c=='('||c=='{'||c=='[') st[++top]=c;
        else if(c==')'||c=='}'||c==']') {
            while(top>=0&&st[top]!='('&&st[top]!='{'&&st[top]!='[')
                postfix[k++]=st[top--];
            top--;
        }
        else {
            while(top>=0&&prec(st[top])&&
                (prec(st[top])>prec(c)||(prec(st[top])==prec(c)&&c!='^')))
                postfix[k++]=st[top--];
            st[++top]=c;
        }
    }
    while(top>=0) postfix[k++]=st[top--];
    postfix[k]='\0';
}

int main() {
    char line[MAX];
    int ch,i,j,have=0;

    do {
        printf("\n===== INFIX TO POSTFIX CONVERTER =====\n");
        printf("1. Read infix expression\n2. Validate expression\n");
        printf("3. Convert to postfix\n4. Exit\nEnter your choice: ");
        scanf("%d",&ch);
        getchar();

        switch(ch) {
            case 1:
                printf("Enter infix expression: ");
                fgets(line,MAX,stdin);
                line[strcspn(line,"\n")]=0;
                for(i=0,j=0;line[i];i++)
                    if(line[i]!=' ') expr[j++]=line[i];
                expr[j]=0;
                have=1;
                printf("Expression stored: %s\n",expr);
                break;

            case 2:
                if(!have) printf("Please read an expression first (option 1).\n");
                else printf("The expression is %s.\n",validate()?"VALID":"INVALID");
                break;

            case 3:
                if(!have) printf("Please read an expression first (option 1).\n");
                else if(validate()) {
                    convert();
                    printf("Infix : %s\nPostfix : %s\n",expr,postfix);
                }
                else printf("Cannot convert: the expression is INVALID.\n");
                break;

            case 4:
                printf("Thank you!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    } while(ch!=4);

    return 0;
}