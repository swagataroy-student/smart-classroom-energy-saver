#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next;
};
struct node *front=NULL,*rear=NULL,*temp;
void display(){
    if(front==NULL&&rear==NULL){
        printf("queue is empty");
        return;
    }
    else{
        temp=front;
        while(temp!=NULL){
            printf("%d->",temp->data);
            temp=temp->next;
        }
        printf("NULL\n");
    }
}
void enqueue(){
    int value;
    struct node *newnode;
    newnode=(struct node*)malloc(sizeof(struct node*));
    if(newnode==NULL){
        printf("overflow");
        return;
    }
    else{
        printf("enter data:");
        scanf("%d",&value);
        newnode->data=value;
        newnode->next=NULL;
        if(front==NULL&&rear==NULL){
            front=rear=newnode;
        }
        else{
            rear->next=newnode;
            rear=newnode;
        }
    }
    printf("queue:");
    display();
}
void dequeue(){
    if(front==NULL&&rear==NULL){
        printf("queue is empty");
        return;
    }
    else{
        temp=front;
        front=front->next;
        free(temp);
    }
    printf("queue:");
    display();
}
int main(){
    int choice;
    while(1){
        printf("menu--\n");
        printf("1.enqueue\n");
        printf("2.dequeue\n");
        printf("3.display\n");
        printf("4.exit\n");
        printf("enter your choice:\n");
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
                    printf("exit--");
                    break;
            default:
                    printf("invalid choice");
        }
    }
    return 0;
}