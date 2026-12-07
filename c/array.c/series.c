#include<stdio.h>
int main(){
    int a[100],d[100],n;
    printf("enter number of elements:");
    scanf("%d",&n);
    printf("enter the array elements:\n");
    for(int i=0;i<n;i++)
        scanf("%d",&a[i]);
    for(int i=0;i<n-1;i++)
        d[i]=a[i+1]-a[i];
        printf("difference series d:\n");
    for(int i=0;i<n-1;i++)
        printf("%d",d[i]);
    printf("\n");

return 0;
}