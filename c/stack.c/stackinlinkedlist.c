#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next;
};
struct node *top=NULL;
void push(){
    int data;
    struct node *newnode;
    printf("enter data:");
    scanf("%d",&data);
    newnode=(struct node*)malloc(sizeof(struct node));
    if(newnode==NULL){
        printf("stack overflow");
        return;
    }
    else{
        newnode->data=data;
        newnode->next=top;
        top=newnode;
    }
    printf("%d is pushed in",data);
}
void pop(){
    struct node *temp;
    if(top==NULL){
        printf("stack underflow");
        return;
    }
    else{
        temp=top;
        printf("%d is popped out",top->data);
        top=top->next;
        free(temp);
    }
}
void peek(){
    if(top==NULL){
        printf("stack is empty");
        return;
    }
    else{
        printf("top element is %d",top->data);
    }
}
void display(){
    struct node *temp;
    if(top==NULL){
        printf("stack is empty");
    }
    else{
        temp=top;
        printf("stack elements are:\n");
        while(temp!=NULL){
            printf("%d\n",temp->data);
            temp=temp->next;
        }
    }
}
int main(){
    int choice;
    while(1){
        printf("--stack operation--\n");
        printf("1.push\n");
        printf("2.pop\n");
        printf("3.peek\n");
        printf("4.display\n");
        printf("5.exit...\n");
        printf("enter your choice:");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                push();
                break;
            case 2:
                pop();
                break;
            case 3:
                peek();
                break;
            case 4:
                display();
                break;
            case 5:
                printf("exit...");
            default:
                printf("invalid choice\n");
        }
    }
    return 0;
}