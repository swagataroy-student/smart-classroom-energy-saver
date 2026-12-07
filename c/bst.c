#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *left,*right;
};
struct node *create(int value){
    struct node *newnode;
    newnode=(struct node*)malloc(sizeof(struct node));
    newnode->data=value;
    newnode->left=NULL;
    newnode->right=NULL;
    return newnode;
}
struct node *insert(struct node *root,int value){
    if(root==NULL){
        return create(value);
    }
    else if(value<root->data){
        root->left=insert(root->left,value);
    }
    else if(value>root->data){
        root->right=insert(root->right,value);
    }
    return root;
}
struct node *findmin(struct node*root){
    if(root->left!=NULL){
        root=root->left;
    }
    return root;
}
struct node *delete(struct node *root,int key){
    struct node *temp;
    if(root==NULL){
        return root;
    }
    if(key<root->data){
        root->left=delete(root->left,key);
    }
    else if(key>root->data){
        root->right=delete(root->right,key);
    }
    else{
        if(root->left==NULL&&root->right==NULL){
            free(root);
            return NULL;
        }
        else if(root->left==NULL){
            temp=root->right;
            free(root);
            return temp;
        }
        else if(root->right==NULL){
            temp=root->left;
            free(root);
            return temp;
        }
        temp=findmin(root->right);
        root->data=temp->data;
        root->right=delete(root->right,temp->data);
    }
    return root;
}
void preorder(struct node *root){
    if(root!=NULL){
        printf("%d ",root->data);
        preorder(root->left);
        preorder(root->right);
    }
}
int main(){
    int n,i,value,key;
    struct node *root=NULL;
    printf("enter no of nodes:");
    scanf("%d",&n);
    for(i=0;i<n;i++){
        printf("enter data:");
        scanf("%d",&value);
        root=insert(root,value);
    }
    printf("preorder before insertion:");
    preorder(root);
    printf("no wants to delete:");
    scanf("%d",&key);
    root=delete(root,key);
    printf("preorder after insertion:");
    preorder(root);
    return 0;
}