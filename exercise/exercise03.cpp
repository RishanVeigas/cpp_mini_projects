#include<iostream>
#include<fstream>
using namespace std;

int main(){
    fstream f("noteed.txt",ios::in |ios::out| ios::app);
    string b;
    if(!f){
          cout<<"File not Found"<<endl;
          return 1;
    }
    f<<"What a Nice Day"<<endl;
    f<<"Starting My mini project journey today"<<endl;
    f<<"ffuuyfyf"<<endl;
    f.seekg(0);
    while(getline(f,b)){
          cout<<b<<endl;
    }
    f.close();
    cout<<"File written successfully"<<endl;
    return 0;
}