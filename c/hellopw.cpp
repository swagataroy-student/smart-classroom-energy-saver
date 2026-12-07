#include <iostream>
using namespace std;
int main(){
    int x,y;
    cout<<"selling price:";
    cin>>x;
    cout<<"cost price:";
    cin>>y;
    if(x>y){
        cout<<"profit";
        cout<<"profit is";
        cout<<x-y;
    }
    else if(x<y){
        cout<<"loss"<<endl;
        cout<<"loss is:";
        cout<<y-x;
    }
    else if(x==y) cout<<"no profit,no loss";
}