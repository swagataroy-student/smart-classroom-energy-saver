#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next;
};
int main(){
    struct node *newnode,*temp,*prevnode,*nextnode;
    struct node *head=NULL;
    int pos,choice,n,i,data;
    printf("enter no of nodes:");
    scanf("%d",&n);
    for(i=1;i<=n;i++){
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
    do{
        printf("\n--menu--\n");
        printf("1.delete from beginning\n");
        printf("3.delete from end\n");
        printf("3.delete from any position\n");
        printf("enter choice:");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                if(head==NULL){
                    printf("list is empty");
                }
                else{
                    temp=head;
                    head=temp->next;
                    free(temp);
                }
            break;
            case 2:
                if(head==NULL){
                    printf("list is empty");
                }
                else{
                    temp=head;
                    while(temp->next!=NULL){
                        prevnode=temp;
                        temp=temp->next;
                    }
                    if(temp==head){
                            head=NULL;
                    }
                    else{
                        prevnode->next=0;
                    }
                    free(temp);
                }
            break;
            case 3:
                temp=head;
                printf("enter position:");
                scanf("%d",&pos);
                if(pos<1||pos>n){
                    printf("invalid position\n");
                }
                else if(pos==1){
                    temp=head;
                    head=temp->next;
                    free(temp);
                    n--;
                    printf("node is deleted");
                }
                else{
                    i=1;
                    while(i<pos-1){
                        temp=temp->next;
                        i++;
                    }
                    nextnode=temp->next;
                    temp->next=nextnode->next;
                    free(nextnode);
                    n--;
                }
                break;
            default:
                printf("invlid choice");
        }
        if(choice>=1||choice<=2&&head!=NULL){
            printf("list after deletion:");
            temp=head;
            while(temp!=NULL){
                printf("%d->",temp->data);
                temp=temp->next;
            }
            printf("NULL\n");
        }
    }
    while(choice!=4);
    return 0;
}