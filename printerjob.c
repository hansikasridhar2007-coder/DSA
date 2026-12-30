#include <stdio.h>
#define MAX 5

int queue[MAX], front=0, rear=-1;

void addJob(int jobId) {
    if(rear==MAX-1)
        printf("Queue OVERFLOW.\n",jobId);
    else {
        queue[++rear]=jobId;
        printf("Print job %d added to the queue.\n",jobId);
    }
}

void processJob() {
    if(front>rear)
        printf("Queue UNDERFLOW! \n");
    else {
        printf("Processing print job %d... Done!\n",queue[front++]);
        if(front>rear) front=0, rear=-1;
    }
}

void countJobs() {
    int i,count=rear-front+1;
    printf("Number of print jobs waiting: %d\n",count);
    if(count>0) {
        printf("Jobs in queue (front to rear): ");
        for(i=front;i<=rear;i++)
            printf("%d ",queue[i]);
        printf("\n");
    }
}

void checkStatus() {
    int count=rear-front+1;
    if(rear==MAX-1)
        printf("Queue is FULL, OVERFLOW condition\n",count,MAX);
    else if(front>rear)
        printf("Queue is EMPTY, UNDERFLOW condition\n");
    else {
        printf("Queue has %d job(s) out of %d.\n",count,MAX);
        printf("Neither overflow nor underflow\n");
    }
}

int main() {
    int choice,jobId,nextJobId=1;

    while(1) {
        printf("\n===== PRINTER QUEUE MENU =====\n");
        printf("1. Add a print job\n");
        printf("2. Process a print job\n");
        printf("3. Display number of waiting jobs\n");
        printf("4. Check Overflow / Underflow status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);

        switch(choice) {
            case 1:
                jobId=nextJobId;
                if(rear!=MAX-1) nextJobId++;
                addJob(jobId);
                break;
            case 2: processJob(); break;
            case 3: countJobs(); break;
            case 4: checkStatus(); break;
            case 5:
                printf("Exiting program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please enter 1 to 5.\n");
        }
    }
}