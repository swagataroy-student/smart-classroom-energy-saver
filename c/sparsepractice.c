#include<stdio.h>
int main(){
    int row,col,i,j,zero=0;
    printf("enter no of row:");
    scanf("%d",&row);
    printf("enter no of columns:");
    scanf("%d",&col);
    int arr[row][col];
    for(i=0;i<row;i++){
        for(j=0;j<col;j++){
            scanf("%d",&arr[i][j]);
            if(arr[i][j]==0){
                zero++;
            }
        }
    }
    if(zero>(row*col)/2){
        printf("sparse matrix");
    
        int nonzero=row*col-zero;
        int triplet[nonzero+1][3];
        triplet[0][0]=row;
        triplet[0][1]=col;
        triplet[0][2]=nonzero;
        int k=1;
        for(i=0;i<row;i++){
            for(j=0;j<col;j++){
                if(arr[i][j]!=0){
                    triplet[k][0]=i;
                    triplet[k][1]=j;
                    triplet[k][2]=arr[i][j];
                    k++;
                }
            }
        }
        printf("\ntriplet representation:\n");
        printf("row\tcolumn\tvalue\n");
        for(i=0;i<=nonzero;i++){
            printf("%d\t%d\t%d\n",triplet[i][0],triplet[i][1],triplet[i][2]);
        }
    }
    else{
        printf("the matrix is not sparse matrix");
    }
    return 0;
}