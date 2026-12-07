#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next;
};
struct node *head=NULL;
void display(){
    struct node *temp;
    if(head==NULL){
        printf("list is empty");
        return;
    }
    temp=head;
    printf("list is:");
    do{
        printf("%d->",temp->data);
        temp=temp->next;
    }while(temp!=head);
    printf("HEAD\n");
}
void beginsert(){
    int value;
    struct node *newnode,*temp;
    newnode=(struct node*)malloc(sizeof(struct node));
    if(newnode==NULL){
        printf("overflow");
        return;
    }
    else{
        printf("enter value:");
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
    printf("list after insertion:");
    display();
}
void endinsert(){
    int value;
    struct node *newnode,*temp;
    newnode=(struct node*)malloc(sizeof(struct node));
    if(newnode==NULL){
        printf("overflow");
        return;
    }
    else{
        printf("enter value:");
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
        }
    }
    printf("list after insertion:");
    display();
}
void insertposition(){
    int value,i,pos;
    struct node *temp,*newnode;
    newnode=(struct node*)malloc(sizeof(struct node));
    if(head==NULL){
        printf("list is empty");
        return;
    }
    else{
        printf("enter position:");
        scanf("%d",&pos);
        if(pos<=0){
            printf("invalid position");
            return;
        }
        else if(pos==1){
            beginsert();
            return;
        }
        else{
            printf("enter value:");
            scanf("%d",&value);
            newnode->data=value;
            temp=head;
            i=1;
            while(i<pos-1){
                temp=temp->next;
                i++;
            }
            
            newnode->next=temp->next;
            temp->next=newnode;
        }
    }
    printf("list after insertion:");
    display();
}
void delete_begin(){
    struct node *temp;
    if(head==NULL){
        printf("underflow");
        return;
    }
    else if(head->next==head){
        free(head);
        head=NULL;
    }
    else{
        temp=head;
        while(temp->next!=head){
            temp=temp->next;
        }
        struct node *del=head;
        temp->next=head->next;
        head=head->next;
        free(del);
    }
    printf("list after deletion:");
    display();
}
void delete_end(){
    struct node *temp;
    if(head==NULL){
        printf("list is empty");
        return;
    }
    else if(head->next==head){
        free(head);
        head=NULL;
    }
    else{
        temp=head;
        while(temp->next->next!=head){
            temp=temp->next;
        }
            free(temp->next);
            temp->next=head;
        
    }
    printf("list after deletion:");
    display();
}
void delete_position(){
    int pos,i;
    struct node *temp;
    if(head==NULL){
        printf("underflow");
        return;
    }
    else{
        printf("enter position:");
        scanf("%d",&pos);
        if(pos<=0){
            printf("invalid postiton");
            return;
        }
        else if(pos==1){
            delete_begin();
            return;
        }
        else{
            temp=head;
            i=1;
            while(i<pos-1){
                temp=temp->next;
                i++;
            }
            struct node *del=temp->next;
            temp->next=del->next;
            free(del);
        }
    }
    printf("list after deletion:");
    display();
}

int main(){
    int choice;
    while(1){
        printf("\n---menu---\n");
        printf("1.insertion at beginning\n");
        printf("2.insertion at end\n");
        printf("3.insertion at position\n");
        printf("4.deletion from beginning\n");
        printf("5.deletion from end\n");
        printf("6.deletion from position\n");
        printf("7..exit\n");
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
                delete_begin();
                break;
            case 5:
                delete_end();
                break;
            case 6:
                delete_position();
                break;
            case 7:
                printf("exit--\n");
                break;
            default:
                printf("invalid position");
        }
    }
    return 0;
}