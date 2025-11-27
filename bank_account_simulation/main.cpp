#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <>
using namespace std;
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
    void setBalance(double &b)
    {
        balance = b;
    }

    
};
class SavingsAccount : public Account{
    using Account::Account;
    public:
    string name = getName();
    string AccNo = getAccNo();
    double bal = getBalance();

};
class CurrentAccount : public Account
{   
    using Account::Account;
    public:
    string name = getName();
    string AccNo = getAccNo();
    double bal = getBalance();
};
int main(){
    CurrentAccount c("rishan","1234",100000);
    cout<<"name"<<c.getName();
    return 0;
}