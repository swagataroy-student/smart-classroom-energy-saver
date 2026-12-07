#include<stdio.h>
#define N 100
int stack[N];
int top=-1;
void push(int x){
    if(top==N-1){
        printf("overflow");
    }
    else{
        top++;
        stack[top]=x;
        printf("%d is pushed in",x);
    }
}
void pop(){
    if(top==-1){
        printf("underflow");
    }
    else{
        printf("%d is popped out",stack[top]);
        top--;
    }
}
void peek(){
    if(top==-1){
        printf("stack is empty");
    }
    else{
        printf("top element:%d",stack[top]);
    }
}
void display(){
    if(top==-1){
        printf("stack is empty");
    }
    else{
        printf("stack elements are:");
        for(int i=top;i>=0;i--){
            printf("%d ",stack[i]);
        }
    }
}
int main(){
    int choice,x;
    while(1){
        printf("--stack elements--\n");
        printf("1.push\n");
        printf("2.pop\n");
        printf("3.peek\n");
        printf("4.display\n");
        printf("5.exit\n");
        printf("enter your choice:");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                printf("enter x:");
                scanf("%d",&x);
                push(x);
                break;
            case 2:
                pop();
                break;
            case 3:
                peek();
                break;
            case 4:
                display();
                break;
            case 5:
                printf("exit...");
            default:
                printf("invalid choice");
        }
    }
    return 0;
}