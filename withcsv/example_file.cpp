#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

class Student
{

public:
    int id;
    string name;
    int age;
    Student(int i, string n, int m) : id(i), name(n), age(m) {}

    string toCSV() const
    {
        string temp = name;
        for (char &c : temp)
        {
            if (c == ',')
            {
                c = ';';
            }
        }
        ostringstream oss;
        oss << id << "," << temp << "," << age;
        return oss.str();
    }

    static Student fromCSV(const string &line)
    {
        stringstream ss(line);
        string Id, Name, Age;
        getline(ss, Id, ',');
        getline(ss, Name, ',');
        getline(ss, Age, ',');
        return Student(stoi(Id),Name,stoi(Age));
    }
};

int main()
{
    vector<Student> students = {
        {1001, "Roger", 45},
        {1004, "Rocks", 50},
        {1002, "Garp", 44},
        {1003, "Whitebeard",55}
    };

    ofstream file("student.csv");
    
    if (!file) {
        cerr << "Error opening file for writing!" << endl;
        return 1;
    }

    for (const auto &s : students)
        file << s.toCSV() << "\n";

    file.close();

    string line;

    cout << "Readung FRom CSV" << endl;

    ifstream in("student.csv");
    if (!in) {
        cerr << "Error opening file for reading!" << endl;
        return 1;
    }
    while (getline(in, line))
    {
        Student s = Student::fromCSV(line);

        cout << "Id" << s.id << " Name " << s.name << " id " << s.age << endl;
    }

    in.close();
    cout << "File closed Successfully!" << endl;
    return 0;
}




