#include<stdio.h>
#include<stdlib.h>
int main(){
    int row,column,i,j;
    printf("enter no of rows:");
    scanf("%d",&row);
    printf("enter no of columns:");
    scanf("%d",&column);
    int **a=(int**)malloc(row*sizeof(int*));
    int **b=(int**)malloc(row*sizeof(int*));
    int **c=(int**)malloc(row*sizeof(int*));
    for(int i=0;i<row;i++){
        a[i]=(int*)malloc(column*sizeof(int));
        b[i]=(int*)malloc(column*sizeof(int));
        c[i]=(int*)malloc(column*sizeof(int));
    }
    printf("enter elements of first matrix:");
    for(int i=0;i<row;i++){
        for(int j=0;j<column;j++){
            scanf("%d",&a[i][j]);
        }
    }
    printf("enter elements of second matrix:");
    for(int i=0;i<row;i++){
        for(int j=0;j<column;j++){
            scanf("%d",&b[i][j]);
        }
    }
    for(int i=0;i<row;i++){
        for(int j=0;j<column;j++){
            c[i][j]=a[i][j]+b[i][j];
        }
    }
    printf("sum of two matrix:");
    for(int i=0;i<row;i++){
        for(int j=0;j<column;j++){
            printf("%d ",c[i][j]);
        }
        printf("\n");
    }
    for(int i=0;i<row;i++){
        free(a[i]);
        free(b[i]);
        free(c[i]);
    }
    free(a);
    free(b);
    free(c);
    return 0;
}