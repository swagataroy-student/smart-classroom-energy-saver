#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next;
};
int main(){
    int data,pos,choice,n;
    struct node *head=NULL,*temp,*newnode;
    int i;
    printf("enter number of nodes:");
    scanf("%d",&n);
    for(i=0;i<n;i++){
        newnode=(struct node*)malloc(sizeof(struct node));
        printf("enter data:");
        scanf("%d",&data);
        newnode->data=data;
        newnode->next=NULL;
        if(head==NULL){
            head=newnode;
            temp=newnode;
        }
        else{
            temp->next=newnode;
            temp=newnode;
        }
    }
    printf("original list:");
    temp=head;
    while(temp!=NULL){
        printf("%d->",temp->data);
        temp=temp->next;
    }
    printf("NULL\n");
    printf("1.insertion at beginning\n");
    printf("2.insertion at end\n");
    printf("3.insertion at any position\n");
    printf("enter choice:");
    scanf("%d",&choice);
    if(choice==1){
        newnode=(struct node*)malloc(sizeof(struct node));
        printf("enter data:");
        scanf("%d",&data);
        newnode->data=data;
        newnode->next=head;
        head=newnode;
    }
    else if(choice==2){
        newnode=(struct node*)malloc(sizeof(struct node));
        printf("enter data:");
        scanf("%d",&data);
        newnode->data=data;
        newnode->next=NULL;
        temp=head;
        while(temp->next!=NULL){
            temp=temp->next;
        }
        temp->next=newnode;
    }
    else if(choice==3){
        printf("enter position:");
        scanf("%d",&pos);
        newnode=(struct node*)malloc(sizeof(struct node));
        printf("enter data:");
        scanf("%d",&data);
        newnode->data=data;
        if(pos==1){
            newnode->next=head;
            head=newnode;
        }
        else{
            temp=head;
            for(i=1;i<pos-1;i++){
                temp=temp->next;
            }
            newnode->next=temp->next;
            temp->next=newnode;
        }
    }
    printf("updated list:");
    temp=head;
    while(temp!=NULL){
        printf("%d->",temp->data);
        temp=temp->next;
    }
    printf("NULL\n");
    return 0;
}