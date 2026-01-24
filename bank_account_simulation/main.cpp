#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include "json.hpp"
using namespace std;
using json = nlohmann::json;
class Account
{
private:
    string name, AccNo;
    double balance;

public:
    Account() : name(""), AccNo(""), balance(0.0) {}
    Account(string n, string A, double b) : name(n), AccNo(A), balance(b) {}

    string getName() const
    {
        return name;
    }
    string getAccNo() const
    {
        return AccNo;
    }
    double getBalance() const
    {
        return balance;
    }
    void setName(const string &n)
    {
        name = n;
    }
    void setBalance(const double &b)
    {
        balance = b;
    }

    json toJSON() const
    {
        json data;
        data["name"] = name;
        data["AccNo"] = AccNo;
        data["balance"] = balance;
        return data;
    }

    static optional<Account> fromJSON(json j)
    {
        try
        {
            string accNo = j["AccNo"];
            double balance = j["balance"];
            string name = j["name"];

            return Account(name, accNo, balance);
        }
        catch(...){
            return nullopt;
        }
    }
};
class SavingsAccount : public Account
{
    using Account::Account;
    vector<Account> savings;

    int findIndexById(string AccNo) const
    {
        for (size_t i = 0; i < savings.size(); i++)
        {
            if (savings[i].getAccNo() == AccNo)
                return static_cast<int>(i);
        }
        return -1;
    }
public:
    string dataFile;
    SavingsAccount(const string &filename = "savings.json") : dataFile(filename)
    {
        loadFromSavingsJSON();
    }

    
  
    void addSAccount()
    {
        string sAccNo;
        string name;
        double balance;
        cout << "Enetr the Account No:";
        getline(cin, sAccNo);
        if (findIndexById(sAccNo) != -1)
        {
            cout << "An Savings account with " << sAccNo << " already exists.\n"
                 << endl;
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter the name" << endl;
        getline(cin, name);
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout<<"Enter the balance:(double)"<<endl;
        if(!(cin>>balance)){
            cout<<"Enter valid balance!";
            return ;
        }
        savings.emplace_back(name,sAccNo,balance);
        cout << "Student added successfully!" << endl;
    }
    void loadFromSavingsJSON()
    {
        savings.clear();
        ifstream f(dataFile);

        if (!f)
        {
            return;
        }
        json j;
        f >> j;
        for (auto &s : j)
        {
            auto maybe = Account::fromJSON(s);
            if (maybe.has_value())
                savings.push_back(maybe.value());
        }
        f.close();
    }
};
class CurrentAccount : public Account
{

    using Account::Account;
    string dataFile;
     vector<Account> current;

    int findIndexById(string AccNo) const
    {
        for (size_t i = 0; i < current.size(); i++)
        {
            if (current[i].getAccNo() == AccNo)
                return static_cast<int>(i);
        }
        return -1;
    }
public:
    CurrentAccount(const string &filename = "current.json") : dataFile(filename)
    {
        loadFromCurrentJSON();
    }
        void addCAccount()
    {
        string aAccNo;
        string name;
        double balance;
        cout << "Enetr the Account No:";
        getline(cin, aAccNo);
        if (findIndexById(aAccNo) != -1)
        {
            cout << "An Savings account with " << aAccNo << " already exists.\n"
                 << endl;
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter the name" << endl;
        getline(cin, name);
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout<<"Enter the balance:(double)"<<endl;
        if(!(cin>>balance)){
            cout<<"Enter valid balance!";
            return ;
        }
        current.emplace_back(name,aAccNo,balance);
        cout << "Student added successfully!" << endl;
    }
    void saveToFile() const
    {
        ofstream out(dataFile, ios::trunc);
        if (!out)
        {
            cout << "Error:cannot open the file for writing:" << dataFile << "\n";
            return;
        }
        json jArr = json::array();

        for (const auto &s : current)
        {
            jArr.push_back(s.toJSON());
        }
        out << jArr.dump(4);
        cout << "Data saved to " << dataFile << '\n';
    }
    void loadFromCurrentJSON()
    {
        current.clear();
        ifstream f(dataFile);

        if (!f)
        {
            return;
        }
        json j;
        f >> j;
        for (auto &s : j)
        {
            auto maybe = Account::fromJSON(s);
            if (maybe.has_value())
                current.push_back(maybe.value());
        }
        f.close();
    }
};
int main()
{
    addSAccount();
    return 0;
}