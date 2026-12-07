#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next;
};
struct node *newnode,*head=NULL,*temp;
void display(){
    if(head==NULL){
        printf("list is empty");
        return;
    }
    else{
        temp=head;
        while(temp!=head){
            printf("%d->",temp->data);
            temp=temp->next;
        }
        printf("HEAD\n");
    }
}
void beginsert(){
    int value;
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
        if(head==NULL){
            head=newnode;
            newnode->next=head;
        }
        else{
            temp=head;
            while(temp->next!=head){
                temp=temp->next;
            }
            newnode->next=head;
            temp->next=newnode;
            head=newnode;
        }
    }
}
void endinsert(){
    int value;
    newnode=(struct node*)malloc(sizeof(struct node));
    if(head==NULL){
        printf("underflow");
        return;
    }
    else{
        printf("enter data:");
        scanf("%d",&value);
        newnode->data=value;
        newnode->next=NULL;
        temp=head;
        while(temp->next!=head){
            temp=temp->next;
        }
        newnode->next=head;
        temp->next=newnode;
    }
}
void insertposition(){
    int pos,value;
    printf("enter position:");
    scanf("%d",&pos);
    if(pos<1){
        printf("invalid position");
        return;
    }
    else{
        newnode=(struct node*)malloc(sizeof(struct node));
        if(head==NULL){
            printf("underflow");
            return;
        }
        else{
            printf("enter data:");
            scanf("%d",&value);
            newnode->data=value;
            newnode->next=NULL;
            temp=head;
            while(temp->next!=head){
                temp=temp->next;
            }
        newnode->next=temp->next;
        temp->next=newnode;
        }
    }
}
void delete_begin(){
    struct node *ptr;
    if(head==NULL){
        printf("list is empty");
        return;
    }
    if(head->next==head){
        free(head);
    }
    else{
        temp=head;
        while(temp->next!=head){
            temp=temp->next;
        }
        ptr=head;
        head=head->next;
        temp->next=head;
        free(ptr);
    }
}
void delete_end(){
    if(head==NULL){
        printf("list is empty");
        return;
    }
    else{
        temp=head;
        while(temp->next->next!=head){
            temp=temp->next;
        }
        ptr=temp->next;
        temp->next=head;
        free(ptr);
    }
}
void delete_position(){
    
}
int main(){
    int n,value,i,choice;
    while(1){
        printf("menu--\n");
        printf("1.insert at beginning\n");
        printf("2.insert at end\n");
        printf("3.insert at any position\n");
        printf("4.exit\n");
        printf("enter your choice:");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                    beginsert();
                    break;
            case 2:
                    endinsert();
                    break;
            case 3:
                    insertposition();
                    break;
            case 4:
                    printf("exit--\n");
                    break;
            default:
                    printf("invalid choice");
        }
    }
    return 0;
}