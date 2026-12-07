#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next,*prev;
};
struct node *head=NULL,*newnode,*temp;
void display(){
    if(head==NULL){
        printf("list is empty");
        return;
    }
    else{
        temp=head;
        while(temp!=NULL){
            printf("%d<->",temp->data);
            temp=temp->next;
        }
        printf("NULL\n");
    }
}
void beginsert(){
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
        newnode->prev=NULL;
        newnode->next=head;
        head->prev=newnode;
        head=newnode;
    }
     printf("list after insertion:");
    display();
}
void endinsert(){
    int value;
    newnode=(struct node*)malloc(sizeof(struct node));
    if(head==NULL){
        printf("overflow");
        return;
    }
    else{
        printf("enter data:");
        scanf("%d",&value);
        newnode->data=value;
        newnode->prev=NULL;
        newnode->next=NULL;
        temp=head;
        while(temp->next!=NULL){
            temp=temp->next;
        }
        newnode->prev=temp;
        temp->next=newnode;
    }
    printf("list after insertion:");
    display();
}
void insert_position(){
    int value,pos,i;
    printf("enter position:");
    scanf("%d",&pos);
    if(pos<1){
        printf("invalid position");
        return;
    }
    else{
        newnode=(struct node*)malloc(sizeof(struct node));
        if(head==NULL){
            printf("list is empty");
            return;
        }
        else{
            printf("enter value:");
            scanf("%d",&value);
            newnode->data=value;
            temp=head;
            i=1;
            while(i<pos){
                temp=temp->next;
                i++;
            }
            newnode->prev=temp;
            newnode->next=temp->next;
            temp->next->prev=newnode;
            temp->next=newnode;
        }
    }
    printf("list after insertion:");
    display();
}
void begin_delete(){
    struct node *ptr;
    if(head==NULL){
        printf("underflow");
        return;
    }
    else{
        ptr=head;
        head=head->next;
        free(ptr);
    }
    printf("list after deletion:");
    display();
}
void end_delete(){
    struct node *ptr;
    if(head==NULL){
        printf("underflow");
        return;
    }
    else{
        temp=head;
        while(temp->next!=NULL){
            temp=temp->next;
        }
        ptr=temp;
        temp->prev->next=NULL;
        free(ptr);
    }
    printf("list after deletion:");
    display();
}
void delete_position(){
    int pos,i;
    struct node *ptr;
    printf("enter position:");
    scanf("%d",&pos);
    if(pos<1){
        printf("invalid position");
        return;
    }
    else{
        if(head==NULL){
            printf("underflow");
            return;
        }
        else{
            if(pos==1){
                begin_delete();
                return;
            }
            temp=head;
            i=1;
            while(i<pos&&temp!=NULL){
                temp=temp->next;
                i++;
            }
            if(temp==NULL){
                printf("invalid position");
                return;
            }
            ptr=temp;
            temp->prev->next=temp->next;
            if(temp->next!=NULL){
                temp->next->prev=temp->prev;
            }
            free(ptr);
        }
    }
    printf("list after deletion:");
    display();
}
int main(){
    int value,n,i,choice;
    printf("enter no of nodes:");
    scanf("%d",&n);
    for(i=0;i<n;i++){
        newnode=(struct node*)malloc(sizeof(struct node));
        printf("enter data:");
        scanf("%d",&value);
        newnode->data=value;
        newnode->prev=NULL;
        newnode->next=NULL;
        if(head==NULL){
            head=newnode;
        }
        else{
            temp=head;
            while(temp->next!=NULL){
                temp=temp->next;
            }
            temp->next=newnode;
            temp->prev=temp;
        }
    }
    while(1){
        printf("menu--\n");
        printf("1.insert at beginning\n");
        printf("2.insert at end\n");
        printf("3.insert at any position\n");
        printf("4.delete from beginning\n");
        printf("5.delete from end\n");
        printf("6.delete from any position\n");
        printf("7.display\n");
        printf("8.exit\n");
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
                    insert_position();
                    break;
            case 4:
                    begin_delete();
                    break;
            case 5:
                    end_delete();
                    break;
            case 6:
                    delete_position();
                    break;
            case 7:
                    display();
                    break;
            case 8:
                    printf("exit--\n");
                    break;
            default:
                    printf("invalid choice\n");
        }
    }
    return 0;
}