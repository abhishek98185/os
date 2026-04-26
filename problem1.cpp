#include<iostream>
using namespace std;
int main(){
    cout<<"enter the number of process";
    int n;
    cin>>n;
    int b[n];
    cout<<"enter the burst time ";
    for(int i =0;i<n;i++){
        cin>>b[i];
    }
    int w[n];
    int sum;
    w[0]=0;
    for(int i =1;i<=n;i++){
        w[i]=w[i-1]+b[i-1];
        sum+=w[i];
    }
    int avg;
    int t[n];
    avg=sum/n;
    for(int i=0;i<n;i++){
        cout<<"process "<<i+1<<endl;
        cout<<"waiting time "<<w[i]<<endl;
        t[i]=w[i]+b[i];
        cout<<"turn arround time "<<t[i]<<endl;
    }
    cout<<avg;
}