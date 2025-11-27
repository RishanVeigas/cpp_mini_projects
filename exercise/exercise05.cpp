#include<iostream>
#include<fstream>
#include<string>
using namespace std;

int main(){
    int a[10],total=0,c;
    cout<<"Enetr ten numbers"<<endl;
    for(int i=0;i<10;i++){
        cin>>a[i];
    }
    fstream f("numbers.txt",ios::in |ios::out| ios::app);
    string b;
    if(!f){
          cout<<"File not Found"<<endl;
          return 1;
    }
    for(int i=0;i<10;i++){
        f<<a[i]<<endl;;
    }
   
    f.seekg(0);
    while(getline(f,b)){
          c=stoi(b);
          total+= c;
    }
    f.close();
    cout<<"File written successfully"<<endl;
    cout<<"Total:"<<total<<endl;
    return 0;
}