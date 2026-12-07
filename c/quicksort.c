#include<stdio.h>
int partition(int arr[],int start,int end){
    int pivot=arr[end];
    int i=(start-1);
    int j;
    for(int j=start;j<=end-1;j++){
        if(arr[j]<pivot){
            i++;
            int t=arr[i];
            arr[i]=arr[j];
            arr[j]=t;
        }
    }
    int t=arr[i+1];
    arr[i+1]=arr[end];
    arr[end]=t;
    return (i+1);
}
void quick(int arr[],int start,int end){
    if(start<end){
        int p=partition(arr,start,end);
        quick(arr,start,p-1);
        quick(arr,p+1,end);
    }
}
void printarr(int arr[],int n){
    int i;
    for(i=0;i<n;i++){
        printf("%d ",arr[i]);
    }
}
int main(){
    int n,i;
    printf("enter n:");
    scanf("%d",&n);
    int arr[n];
    for(i=0;i<n;i++){
        scanf("%d",&arr[i]);
    }
    printf("array before sorting:");
    printarr(arr,n);
    quick(arr,0,n-1);
    printf("array after sorting:");
    printarr(arr,n);
    return 0;
}