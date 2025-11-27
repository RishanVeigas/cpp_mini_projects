#include<iostream>
#include<fstream>
using namespace std;

int main(){
    ofstream f("noteed.txt",ios::app);
    if(!f){
          cout<<"File not Found"<<endl;
          return 1;
    }
    f<<""<<endl;
    f<<"hii! bro"<<endl;
    f<<"What a Nice Day"<<endl;
    f<<"Starting My mini project journey today"<<endl;
    f<<"ffuuyfyf"<<endl;
    f.close();
    cout<<"File written successfully"<<endl;
    return 0;
}