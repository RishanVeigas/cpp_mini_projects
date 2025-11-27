#include<iostream>
#include<fstream>
#include<string>
#include<sstream>

using namespace std;
struct Student
{
     string name;
     int age,rollno;
};

int main(){
     Student a[2];
    for(int i=0;i<2;i++){
        cout<<"Enter the details of "<<i+1<<" student(rollno,name,age)"<<endl;
        cin>>a[i].rollno;
        cin>>a[i].name;
        cin>>a[i].age;
        
    }

    fstream f("student.txt",ios::in |ios::out| ios::app);
    string b,w;
    
    if(!f){
          cout<<"File not Found"<<endl;
          return 1;
    }
    for(int i=0;i<2;i++){
        f<<a[i].rollno<<" "<<a[i].name<<" "<<a[i].age<<endl;;
    }
    f.seekg(0);
    while(getline(f,b)){
          stringstream ss(b);
          while(ss>>w){
             cout<<w<<endl;
          }
          cout<<endl;
    }
    f.close();
    cout<<"File written successfully"<<endl;
    return 0;
}