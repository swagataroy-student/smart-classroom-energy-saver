#include<stdio.h>
#define N 5
int queue[N];
int front=-1;
int rear=-1;
void enqueue(){
    int value;
    if(rear==N-1){
        printf("overflow");
        return;
    }
    printf("enter value:");
    scanf("%d",&value);
    if(front==-1&&rear==-1){
        front=rear=0;
        queue[rear]=value;
    }
    else{
        rear++;
        queue[rear]=value;
        printf("%d is inserted into queue",value);
    }
}
void dequeue(){
    if(front==-1&&rear==-1){
        printf("underflow");
        return;
    }
    else{
        printf("%d is deleted from queue",queue[front]);
        if(front==rear){
            front=rear=-1;
        }
        else{
        front++;
        }
    }
}
void display(){
    int i;
    if(front==-1||front>rear){
        printf("queue is empty");
        return;
    }
    else{
        printf("queue elements:");
        for(i=front;i<=rear;i++){
            printf("%d ",queue[i]);
        }
    }
}
int main(){
    int choice;
    while(1){
        printf("\n---queue operations---\n");
        printf("1.enqueue\n");
        printf("2.dequeue\n");
        printf("3.display\n");
        printf("4.exit\n");
        printf("enter your choice:");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                enqueue();
                break;
            case 2:
                dequeue();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("exit---\n");
                break;
            default:
                printf("invalid choice\n");
        }
    }
    return 0;
}