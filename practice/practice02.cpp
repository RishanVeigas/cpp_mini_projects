#include<iostream>
#include<fstream>
using namespace std;

int main(){
    ifstream f("practice.txt");
    string line;
    if(!f){
           cout<<"File not found !"<<endl;
           return 1;

    }
    while(getline(f,line)){
           cout<<line<<endl;
    }
     f.close();
     cout<<"File closed Successfully!"<<endl;
    return 0;
}