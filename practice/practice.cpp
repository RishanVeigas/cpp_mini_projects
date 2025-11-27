#include<iostream>
#include<fstream>
using namespace std;

int main(){
     ofstream file("practice.txt");

     if(!file){
           cout<<"Error in Opening the file"<<endl;
           return 1;
     }
     file<<"Hii ! Bro"<<endl;
     file<<"What a Nice Day"<<endl;
     file<<"Starting My mini project journey today"<<endl;
     file.close();
     cout<<"File closed Successfully!"<<endl;
     return 0;
}