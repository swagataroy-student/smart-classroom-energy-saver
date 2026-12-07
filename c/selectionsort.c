#include<stdio.h>
void selection_sort(int n,int arr[]){
    for(int i=0;i<n-1;i++){
        int min=i;
        for(int j=i+1;j<n;j++){
            if(arr[j]<arr[min]){
                min=j;
            }
        }
        if(min!=i){
            int temp=arr[i];
            arr[i]=arr[min];
            arr[min]=temp;
        }
    }
}
int main(){
    int n;
    printf("enter size of array:");
    scanf("%d",&n);
    int arr[n];
    for(int i=0;i<n;i++){
        scanf("%d",&arr[i]);
    }
    printf("array before sorted:");
    for(int i=0;i<n;i++){
        printf("%d ",arr[i]);
    }
    selection_sort(n,arr);
    printf("array after sorting:");
    for(int i=0;i<n;i++){
        printf("%d ",arr[i]);
    }
    return 0;
}