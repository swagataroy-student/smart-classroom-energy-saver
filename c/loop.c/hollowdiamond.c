#include<stdio.h>
int main(){
    int n,i,j;
    printf("enter the size of the square(odd number recomended):");
    scanf("%d",&n);
    for(i=1;i<=n;i++){
        for(j=1;j<=n;j++){
            if(j>(n/2+2)-i&&j<(n/2+i)&&j>i-(n/2)
            &&
            j<n-(i-(n/2)-1))
              printf("");
            else
                printf("*");
            }
            printf("\n");
        }
    
    return 0;
}