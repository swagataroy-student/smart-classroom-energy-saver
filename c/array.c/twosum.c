#include<stdio.h>
#include<stdbool.h>
    bool twosum(int arr[],int target,int n){
        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                if(arr[i]+arr[j]==target){
                    return true;
                }
            }
        }
        return false;
    }
    int main(){
    int n,i;
    printf("enter size:");
    scanf("%d",&n);
    int arr[n];
    for(i=0;i<n;i++){
        scanf("%d",&arr[i]);
    }
    int target=14;
    if(twosum(arr,target,n)) printf("true\n");
    else printf("false\n");
    return 0;
}