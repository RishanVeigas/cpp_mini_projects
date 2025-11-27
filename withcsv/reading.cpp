#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

int main()
{
    ifstream file("notes.csv");
    string line,Id,Name,Age;
    if (!file)
    {
        cout << "Error in Opening the file" << endl;
        return 1;
    }
    while (getline(file, line))
    {
        stringstream ss(line);
        getline(ss, Id, ',');
        getline(ss, Name, ',');
        getline(ss, Age,',');
        cout<<"Id"<<Id<<" Name "<<Name<<" id "<<Age<<endl;
    }
    
    file.close();
    cout << "File closed Successfully!" << endl;
    return 0;
}