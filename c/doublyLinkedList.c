#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *next;
    struct node *prev;
};
struct node *head=NULL;
void display(){
    struct node *temp;
    if(head==NULL){
        printf("list is empty");
        return;
    }
        printf("list is:");
        temp=head;
        while(temp!=NULL){
            printf("%d->",temp->data);
            temp=temp->next;
        }
    printf("NULL\n");
}
void beginsert(){
    struct node *newnode;
    int value;
    newnode=(struct node*)malloc(sizeof(struct node));
    printf("enter value:");
    scanf("%d",&value);
    newnode->data=value;
    newnode->next=NULL;
    newnode->prev=NULL;
    if(head!=NULL){
        newnode->next=head;
        head->prev=newnode;
    }
    head=newnode;
    printf("list after insertion:");
    display();
}
void endinsert(){
    struct node *newnode,*temp;
    int value;
    newnode=(struct node*)malloc(sizeof(struct node));
    printf("enter value:");
    scanf("%d",&value);
    newnode->data=value;
    newnode->next=NULL;
    newnode->prev=NULL;
    if(head==NULL){
        head=newnode;
        printf("list after insertion:");
        display();
        return;
    }
        temp=head;
        while(temp->next!=NULL){
            temp=temp->next;
        }
            newnode->prev=temp;
            temp->next=newnode;
            temp=newnode;

    printf("list after insertion:");
    display();
}
void insertatposition(){
    int pos,value,i;
    struct node *newnode,*temp;
    printf("enter position:");
    scanf("%d",&pos);
    if(pos<=0){
        printf("invlid position");
        return;
    }
    newnode=(struct node*)malloc(sizeof(struct node));
    printf("enter value:");
    scanf("%d",&value);
    newnode->data=value;
    newnode->next=NULL;
    newnode->prev=NULL;
    temp=head;
    if(head==NULL){
        printf("list is empty");
    }
    else{
        i=1;
        while(i<pos){
            temp=temp->next;
            i++;
        }
        newnode->prev=temp;
        newnode->next=temp->next;
        temp->next=newnode;
        temp->next->prev=newnode;
    }
    printf("list after insertion:");
    display();
}
void delete_begin(){
    struct node *temp;
    if(head==NULL){
        printf("list is empty");
        return;
    }
    else{
        temp=head;
        head=temp->next;
        head->prev=NULL;
        free(temp);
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
    else{
        temp=head;
        while(temp->next!=NULL){
            temp=temp->next;
        }
    if(temp->prev!=NULL) temp->prev->next=NULL;
    else head=NULL;
        free(temp);
    }
    printf("list after deletion:");
    display();
}
void delete_position(){
    int pos,i;
    struct node *temp;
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
       if(temp->prev!=NULL) temp->prev->next=temp->next;
       else head=temp->next;
        if(temp->next!=NULL) temp->next->prev=temp->prev;
        free(temp);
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
        printf("4.deletion at beginning\n");
        printf("5.deletion at end\n");
        printf("6.deletion at position\n");
        printf("7.exit\n");
        printf("enter choice:");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                beginsert();
                break;
            case 2:
                endinsert();
                break;
            case 3:
                insertatposition();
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
                printf("exit---");
                break;
            default:
                printf("invalid choice\n");
        }
    }
    return 0;
}
