#include<iostream>
#include<fstream>
using namespace std;

int main(){
    fstream f("data.txt",ios::in|ios::out|ios::app);
    string line;
    if(!f){
           cout<<"File not found !"<<endl;
           return 1;

    }
    f<<"hii its a new file"<<endl;
    f<<"Let's Start coding"<<endl;
    f.seekg(0);

    while(getline(f,line)){
           cout<<line<<endl;
    }
     f.close();
     cout<<"File closed Successfully!"<<endl;
    return 0;
}