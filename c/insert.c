#include<stdio.h>
#include<stdlib.h>
int main(){
    int n;
    printf("enter size of array:");
    scanf("%d",&n);
    int *arr=(int*)malloc(n*sizeof(int));
    if(arr==NULL){
        printf("memory allocation failed");
    return 1;
    }
    printf("enter array elements:");
    for(int i=0;i<n;i++) scanf("%d",&arr[i]);
    int pos,value;
    printf("enter element:");
    scanf("%d",&value);
    printf("enter position:");
    scanf("%d",&pos);
    for(int i=n-1;i>=pos-1;i--){
        arr[i+1]=arr[i];
    }
    arr[pos-1]=value;
    n++;
    printf("array after insertion:");
    for(int i=0;i<n;i++) printf("%d ",arr[i]);
    free(arr);
    return 0;
}