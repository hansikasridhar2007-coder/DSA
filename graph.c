#include <stdio.h>
#include <string.h>
#define MAX 20

char city[MAX][30];
int a[MAX][MAX],v[MAX],n;

int indexOf(char s[]) {
    for(int i=0;i<n;i++)
        if(!strcmp(city[i],s)) return i;
    return -1;
}

void dfs(int x) {
    v[x]=1;
    for(int i=0;i<n;i++)
        if(a[x][i] && !v[i]) dfs(i);
}

void create() {
    int r,x,y;
    char s[30],t[30];

    printf("Enter number of cities (1 to %d): ",MAX);
    scanf("%d",&n);
    if(n<1 || n>MAX) {
        printf("Invalid number of cities.\n"); n=0; return;
    }

    for(int i=0;i<n;i++) {
        printf("Enter name of city %d: ",i+1);
        scanf("%s",city[i]);
    }

    memset(a,0,sizeof(a));
    printf("Enter number of roads: ");
    scanf("%d",&r);

    for(int i=0;i<r;) {
        printf("Road %d - enter the two cities it connects: ",i+1);
        scanf("%s%s",s,t);
        x=indexOf(s); y=indexOf(t);

        if(x<0 || y<0)
            printf("Error: city not found. Try again.\n");
        else if(x==y)
            printf("Error: a road must connect two different cities. Try again.\n");
        else a[x][y]=a[y][x]=1,i++;
    }
    printf("Graph created successfully.\n");
}

void display() {
    printf("\nAdjacency Matrix:\n\n%-12s","");
    for(int i=0;i<n;i++) printf("%-12s",city[i]);
    printf("\n");

    for(int i=0;i<n;i++) {
        printf("%-12s",city[i]);
        for(int j=0;j<n;j++) printf("%-12d",a[i][j]);
        printf("\n");
    }

    printf("\nDirect roads from each city:\n");
    for(int i=0;i<n;i++) {
        int c=0;
        printf("%s : ",city[i]);
        for(int j=0;j<n;j++)
            if(a[i][j]) printf("%s ",city[j]),c++;
        if(!c) printf("(no roads)");
        printf("\n");
    }
}

void reachable() {
    char s[30];
    int x,c=0;

    printf("Enter the starting city: ");
    scanf("%s",s);
    x=indexOf(s);

    if(x<0) { printf("City '%s' not found.\n",s); return; }

    memset(v,0,sizeof(v));
    dfs(x);
    printf("Cities reachable from %s: ",s);

    for(int i=0;i<n;i++)
        if(v[i] && i!=x) printf("%s ",city[i]),c++;

    if(!c) printf("none (no road leads out of %s)",s);
    printf("\n");
}

void connected() {
    char s[30],t[30];
    int x,y;

    printf("Enter the two cities: ");
    scanf("%s%s",s,t);
    x=indexOf(s); y=indexOf(t);

    if(x<0 || y<0) {
        printf("Error: one or both cities not found.\n"); return;
    }

    memset(v,0,sizeof(v));
    dfs(x);

    printf("%s, %s %s connected by road.\n",
        v[y]?"YES":"NO",s,t);
}

int main() {
    int ch;
    do {
        printf("\n===== CITY CONNECTIVITY ANALYSIS =====\n");
        printf("1. Create graph\n2. Display graph\n");
        printf("3. Print cities reachable from a given city\n");
        printf("4. Check if two cities are connected\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&ch);

        if(ch>=2 && ch<=4 && !n) {
            printf("Please create the graph first (option 1).\n");
            continue;
        }

        switch(ch) {
            case 1: create(); break;
            case 2: display(); break;
            case 3: reachable(); break;
            case 4: connected(); break;
            case 5: printf("Thank you!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while(ch!=5);
}