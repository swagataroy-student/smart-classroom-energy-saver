#include<stdio.h>
int main(){
    int n;
    printf("enter size of array:");
    scanf("%d",&n);
    int arr[n];
    for(int i=0;i<n;i++) scanf("%d",&arr[i]);
    int pos;
    printf("enter position:");
    scanf("%d",&pos);
    for(int i=pos-1;i<n;i++){
        arr[i]=arr[i+1];
    }
    n--;
    printf("array after deletion:");
    for(int i=0;i<n;i++) printf("%d ",arr[i]);
    return 0;
}