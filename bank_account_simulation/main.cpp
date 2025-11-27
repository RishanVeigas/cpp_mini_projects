#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
class Account
{
protected:
    string name,AccNo;
    double balance;

public:
    Account() : name(""), AccNo(""), balance(0.0) {}
    Account(string n, string A, double b) : name(n), AccNo(A), balance(b) {}

    void getName() const
    {
        return name;
    }
    void getAccNo() const
    {
        return AccNo;
    }
    void getBalance() const
    {
        return balance;
    }
    void setName(const string &n)
    {
        name = n;
    }
    void setBalance(double &b)
    {
        balance = b;
    }

    string toCSV() const{
        string temp;
    }
};
class SavingsAccount : public Account
{
};
class CurrentAccount : public Account
{
};