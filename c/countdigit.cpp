#include<iostream>
using namespace std;
int main(){
    int n,product=1;
    cout<<"enter number";
    cin>>n;
    for(int i=n;i>0;i--){
        product*=i;
    }
    cout<<"factorial is:";
    cout<<product;
}