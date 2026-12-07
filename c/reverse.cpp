#include<iostream>
using namespace std;
void name(int i,int n){
    if(i>n) return;
    else{
        cout<<"my name is swagata"<<endl;
    }
    name(i+1,n);
}
int main(){
    int n;
    cout<<"enter n:";
    cin>>n;
    name(1,n);
}