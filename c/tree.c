#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *left,*right;
};
struct node *create(int key){
    struct node *newnode;
    newnode=(struct node*)malloc(sizeof(struct node));
    newnode->data=key;
    newnode->left=NULL;
    newnode->right=NULL;
    return newnode;
}
struct node *insert(struct node*root,int key){
    struct node *prev=NULL;
    struct node *newnode;
    if(root==NULL){
        return create(key);
    }
    else if(key<root->data){
        root->left=insert(root->left,key);
    }
    else{
        root->right=insert(root->right,key);
    }
    return root;
}
void inorder(struct node *root){
    if(root!=NULL){
        inorder(root->left);
        printf("%d ",root->data);
        inorder(root->right);
    }
}
int main(){
    struct node *root=NULL;
    int key,choice;
    while(1){
        printf("\nbinary search tree:\n");
        printf("1.insert a node\n");
        printf("2.inorder traversal\n");
        printf("3.exit...\n");
        printf("enter your choice:");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                printf("enter value to insert:");
                scanf("%d",&key);
                root=insert(root,key);
                printf("node inserted successfully");
                break;
            case 2:
                if(root==NULL){
                    printf("tree is empty");
                }
                else{
                    printf("inorder traversal:\n");
                    inorder(root);
                }
                break;
            case 3:
                printf("exit---");
                break;
            default:
                printf("invalid choice\n");
        }
    }
    return 0;
}