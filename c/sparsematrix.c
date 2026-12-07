#include<stdio.h>
int main(){
    int i,j,k,row,col;
    int zero=0;
    printf("enter no of row:");
    scanf("%d",&row);
    printf("enter no of column:");
    scanf("%d",&col);
    int arr[row][col];
    printf("matrix elements are:");
    for(i=0;i<row;i++){
        for(j=0;j<col;j++){
            scanf("%d",&arr[i][j]);
            if(arr[i][j]==0){
                zero++;
            }
        }
    }
    if(zero>(row*col)/2){
        printf("the matrix is sparse matrix");
        int nonzero=(row*col)-zero;
        int triplet[nonzero+1][3];
        int k=1;
        triplet[0][0]=row;
        triplet[0][1]=col;
        triplet[0][2]=nonzero;
        for(int i=0;i<row;i++){
            for(int j=0;j<col;j++){
                if(arr[i][j]!=0){
                    triplet[k][0]=i;
                    triplet[k][1]=j;
                    triplet[k][2]=arr[i][j];
                    k++;
                }
            }
        }
        printf("'triplet representation:");
        printf("row\tcol\tvalue\n");
        for(int i=0;i<=nonzero;i++){
            printf("%d\t%d\t%d\n",triplet[i][0],triplet[i][1],triplet[i][2]);
        }
    }
    else{
        printf("the matrix is not sparse matrix");
    }
    return 0;
}