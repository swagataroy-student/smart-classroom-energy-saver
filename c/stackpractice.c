#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next;
};
struct node *top=NULL,*newnode,*temp;
void display(){
    if(top==NULL){
        printf("stack is empty");
        return;
    }
    else{
        temp=top;
        while(temp!=NULL){
            printf("%d->",temp->data);
            temp=temp->next;
        }
        printf("NULL\n");
    }
}
void push(){
    int value;
    newnode=(struct node*)malloc(sizeof(struct node));
    if(newnode==NULL){
        printf("overflow");
        return;
    }
    else{
        printf("enter data:");
        scanf("%d",&value);
        newnode->data=value;
        newnode->next=top;
        top=newnode;
    }
    printf("list after push:");
    display();
}
void pop(){
    if(top==NULL){
        printf("list is empty");
        return;
    }
    else{
        temp=top;
        top=temp->next;
        free(temp);
    }
     printf("list after pop:");
    display();
}
int main(){
    int choice;
    while(1){
        printf("menu--\n");
        printf("1.push\n");
        printf("2.pop\n");
        printf("3.display\n");
        printf("4.exit\n");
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
                    display();
                    break;
            case 4:
                    printf("exit--");
                    break;
            default:
                    printf("invalid choice\n");
        }
    }
}