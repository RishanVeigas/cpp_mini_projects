#include<iostream>
#include<fstream>
using namespace std;

int main(){
    ifstream f("note.txt");
    string s;
    if(!f){
          cout<<"File not Found"<<endl;
          return 1;
    }
    while(getline(f,s)){
          cout<<s<<endl;
    }
    f.close();
    cout<<"File written successfully"<<endl;
    return 0;
}