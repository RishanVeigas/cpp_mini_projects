#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <limits>
#include <algorithm>
#include <cctype>
#include <optional>
using namespace std;
class Student
{
private:
    int id;
    string name;
    double marks;

public:
    Student() : id(0), name(""), marks(0.0) {}
    Student(int i, string s, double m) : id(i), name(s), marks(m) {}

    int getId() const { return id; }
    string getName() const { return name; }
    double getMarks() const { return marks; }

    void setName(const string &n) { name = n; }
    void setMarks(double &m) { marks = m; }

    string toCSV() const
    {

        string temp = name;
        for (char &c : temp)
            if (c == ',')
                c = ';';
        ostringstream oss;
        oss << id << "," << temp << "," << marks;
        return oss.str();
    }

    static optional<Student> fromCSV(const string &line)
    {
        stringstream ss(line);
        string token;

        vector<string> parts;

        while (getline(ss, token, ','))
            parts.push_back(token);

        if (parts.size() != 3)
            return nullopt;

        try
        {
            int id = stoi(parts[0]);
            string name = parts[1];
            double marks = stod(parts[2]);
            return Student(id, name, marks);
        }
        catch (...)
        {
            return nullopt;
        }
    }

    void display() const
    {
        cout << left << setw(6) << id
             << " | " << setw(20) << name
             << " | Marks: " << setw(6) << marks << '\n';
    }
};

class StudentManager
{
private:
    vector<Student> students;
    string dataFile;

    int findIndexById(int id) const
    {
        for (size_t i = 0; i < students.size(); i++)
        {
            if (students[i].getId() == id)
                return static_cast<int>(i);
        }
        return -1;
    }

public:
    StudentManager(const string &filename = "students.txt") : dataFile(filename)
    {
        loadFromFile();
    }
    ~StudentManager()
    {
    }
    void addStudent()
    {
        int id;
        string name;
        double marks;
        cout << "Enetr the Student id(integer):";
        if (!(cin >> id))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid inputs for ID.\n"
                 << endl;
            return;
        }
        if (findIndexById(id) != -1)
        {
            cout << "A student with ID " << id << " already exists.\n"
                 << endl;
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter the name" << endl;
        getline(cin, name);
        cout << "Enter the marks:" << endl;
        if (!(cin >> marks))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input for marks\n";
            return;
        }
        if (marks < 0.0 || marks > 100.0)
        {
            cout << "Marks must be in the range of 0 to 100.\n"
                 << endl;
            return;
        }
        students.emplace_back(id, name, marks);
        cout << "Student added successfully!" << endl;
    }

    void displayAll() const
    {
        if (students.empty())
        {
            cout << "No students to display.\n"
                 << endl;
            return;
        }
        cout << "All Students (" << students.size() << "):\n";
        cout << "ID     | Name                 | Marks\n";
        cout << "----------------------------------------\n";
        for (const auto &s : students)
            s.display();
    }

    void searchById() const
    {
        int id;
        int value = -1;
        cout << "Enter the id to serach:" << endl;
        if (!(cin >> id))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        for (size_t i = 0; i < students.size(); i++)
        {
            if (students[i].getId() == id)
            {
                value = static_cast<int>(i);
                break;
            }
        }
        if (value==-1)
        {
            cout << "Student with ID " << id << " not found" << endl;
            return;
        }
        cout << "ID     | Name                 | Marks\n";
        cout << "----------------------------------------\n";
        students[value].display();
    }

    void searchByName() const
    {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string n;

        cout << "Enter the name(or partial name) to serach:" << endl;
        getline(cin, n);

        if (n.empty())
        {
            cout << "Empty Search item" << endl;
            return;
        }
        vector<const Student *> results;

        for (const auto &s : students)
        {
            string nameLower = s.getName();
            string nLower = n;

            transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);
            transform(nLower.begin(), nLower.end(), nLower.begin(), ::tolower);

            if (nameLower.find(nLower) != string::npos)
                results.push_back(&s);
        }
        if (results.empty())
            cout << "No matcching student found" << endl;
        else
        {
            cout << "ID     | Name                 | Marks\n";
            cout << "----------------------------------------\n";
            for (const Student *&s : results)
                s->display();
        }
    }

    void updateStudent()
    {
        int id;
        cout << "Enter the id of student to update:" << endl;
        if (!(cin >> id))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid Id!" << endl;
            return;
        }
        int idx = findIndexById(id);
        if (idx == -1)
        {
            cout << "Student not found.\n";
            return;
        }
        cout << "Current data:\n";
        students[idx].display();
        cout << "What do you want to update?\n";
        cout << "1. Name\n2. Marks\n3. Both\nChoice: ";
        int ch;
        if (!(cin >> ch))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter something!" << endl;
        }
        if (ch == 1 || ch == 3)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter new name:" << endl;
            string newName;
            getline(cin, newName);
            students[idx].setName(newName);
        }
        if (ch == 2 || ch == 3)
        {
            cout << "Enter new marks:" << endl;
            double newMarks;
            if (!(cin >> newMarks))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "invalid input!" << endl;
                return;
            }
            if (newMarks > 100.0 || newMarks < 0.0)
            {
                cout << "Marks must in the range of 0 to 100" << endl;
                return;
            }
            students[idx].setMarks(newMarks);
        }
        cout << "Student Updated" << endl;
    }

    void deleteStudent()
    {
        int id;
        cout << "Enter student id to delete:" << endl;
        if (!(cin >> id))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "invalid input!" << endl;
            return;
        }
        auto it = remove_if(students.begin(), students.end(), [&](const Student &s)
                            { return s.getId() == id; });
        if (it == students.end())
        {
            cout << "no student with Id " << id << " found";
        }
        else
        {
            students.erase(it, students.end());
            cout << "Student deleted (if existed).\n";
        }
    }

    void sortByMarksDescending(){
        sort(students.begin(),students.end(),[](const Student &a,const Student &b){
            return a.getMarks()>b.getMarks();
        
        });
        cout << "Sorted by marks (high → low).\n";
    }

    void sortByIdAscending(){
        sort(students.begin(),students.end(),[](const Student &a,const Student &b){
            return a.getId()<b.getId();
        
        });
        cout << "Sorted by id (low → high).\n";
    }
    void saveToFile()const {
        ofstream out(dataFile,ios::trunc);
        if(!out){
            cout<<"Error:cannot open the file for writing:"<<dataFile<<"\n";
            return;
        }
        for(const auto &s:students){
            out<< s.toCSV()<<"\n";
        }
        cout << "Data saved to " << dataFile << '\n';
    }

    void loadFromFile(){
        students.clear();
        ifstream in(dataFile);
         if(!in){
            
            return;
        }
        string line;
        while(getline(in,line)){
            if(line.empty()){
                continue;
            }
            auto maybe=Student::fromCSV(line);
            if(maybe.has_value()) students.push_back(maybe.value());

        }
        in.close();
    }
    void menu() {
        while (true) {
            cout << "\n=== Student Management System ===\n";
            cout << "1. Add Student\n";
            cout << "2. Display All Students\n";
            cout << "3. Search by ID\n";
            cout << "4. Search by Name (partial)\n";
            cout << "5. Update Student\n";
            cout << "6. Delete Student\n";
            cout << "7. Sort by Marks (desc)\n";
            cout << "8. Sort by ID (asc)\n";
            cout << "9. Save to File\n";
            cout << "0. Save & Exit\n";
            cout << "Enter choice: ";
            int choice;
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Try again.\n";
                continue;
            }
            switch (choice) {
                case 1: addStudent(); break;
                case 2: displayAll(); break;
                case 3: searchById(); break;
                case 4: searchByName(); break;
                case 5: updateStudent(); break;
                case 6: deleteStudent(); break;
                case 7: sortByMarksDescending(); break;
                case 8: sortByIdAscending(); break;
                case 9: saveToFile(); break;
                case 0:
                    saveToFile();
                    cout << "Exiting. Goodbye!\n";
                    return;
                default:
                    cout << "Unknown option. Try again.\n";
            }
        }
    }

};

int main()
{
 

    cout << "Starting Student Management System...\n";
    StudentManager mgr("students.txt");
    mgr.menu();
    return 0;
}