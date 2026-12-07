#include<stdio.h>
int main(){
    int r1,r2,c1,c2;
    printf("enter no of row of 1st matrix:");
    scanf("%d",&r1);
    printf("enter no of column of 1st matrix:");
    scanf("%d",&c1);
    printf("enter no of row of 2nd matrix:");
    scanf("%d",&r2);
    printf("enter no of column of 2nd matrix:");
    scanf("%d",&c2);
    int a[r1][c1],b[r2][c2],c[r1][c2];
    if(c1!=r2){
        printf("multiplication is not possible");
        return 0;
    }
    else{
        printf("elements of 1st matrix:");
        for(int i=0;i<r1;i++){
            for(int j=0;j<c1;j++){
                scanf("%d",&a[i][j]);
            }
        }
        printf("elments of 2nd matrix:");
        for(int i=0;i<r2;i++){
            for(int j=0;j<c2;j++){
                scanf("%d",&b[i][j]);
            }
        }
        for(int i=0;i<r1;i++){
            for(int j=0;j<c2;j++){
                int sum=0;
                for(int k=0;k<c1;k++){
                    sum=sum+a[i][k]*b[k][j];
                }
                c[i][j]=sum;
            }
        }
        printf("resultant matrix:");
        for(int i=0;i<r1;i++){
            for(int j=0;j<c2;j++){
                printf("%d ",c[i][j]);
            }
            printf("\n");
        }
    }
    return 0;
}