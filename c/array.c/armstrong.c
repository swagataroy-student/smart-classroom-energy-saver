#include<stdio.h>
#include<math.h>
int isArmstrong(int num){
    int orginal=num;
    int sum=0;
    int digits=0;
    int temp=num;
    while(temp>0){
        digits++
        temp/=10;
    }
    temp=num;
    while(temp>0){
        int digit= temp%10;
        sum+=pow(digit,digits);
        temp/=10;
    }
    if(sum == original)
    return 1;
    else
    return 0;
}
int main(){
    int number;
    printf("enter a number");
    scanf("%d",&number);
    if(is armstrong(number))
    printf("%d is an armstrong number:\n",number);
    else
    printf("%d is not an armstrong number:\n",number);
    return 0;
}