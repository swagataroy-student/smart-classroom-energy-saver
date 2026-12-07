#include<stdio.h>
int main(){
    int n;
    printf("enter a number:");
    scanf("%d",&n);
    int original=n;
    int ld,r=0;
    while(n!=0){
        ld=n%10;
        r=(r*10)+ld;
        n=n/10;
    }
    if(original==r){
        printf("palindrome");
    }
    else{
        printf("invalid");
    }
    return 0;
}