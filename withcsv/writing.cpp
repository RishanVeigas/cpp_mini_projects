#include<iostream>
#include<fstream>
using namespace std;

int main(){
     ofstream file("notes.csv");

     if(!file){
           cout<<"Error in Opening the file"<<endl;
           return 1;
     }
     file<<"ID,Name,Age"<<endl;
     file<<"1001,Luffy,19"<<endl;
     file<<"1002,Zoro,21"<<endl;
     file<<"1003,Nami,19"<<endl;
     file.close();
     cout<<"File closed Successfully!"<<endl;
     return 0;
}