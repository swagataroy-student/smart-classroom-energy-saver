#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next;
};
struct node *head,*newnode,*temp;
int main(){
    int n,i;
    printf("enter number of nodes:");
    scanf("%d",&n);
    head=0;
    for(i=1;i<=n;i++){
        newnode=(struct node*)malloc(sizeof(struct node));
        printf("enter data:");
        scanf("%d",&newnode->data);
        newnode->next=0;
        if(head==0) head=temp=newnode;
        else{
            temp->next=newnode;
            temp=newnode;
        }
    }
    temp=head;
    printf("linked list:");
    while(temp!=NULL){
        printf("%d->",temp->data);
        temp=temp->next;
    }
    printf("NULL");
    return 0;
}
