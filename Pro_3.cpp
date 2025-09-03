#include <iostream>
using namespace std;

class BankAccount
{
protected:
    int accountNumber;
    string accountHolderName;
    double balance;

public:
    BankAccount(int accNo, string name, double bal = 0.0)
    {
        accountNumber = accNo;
        accountHolderName = name;
        balance = bal;
    }

    void deposit(double amount)
    {
        if (amount > 0)
        {
            balance += amount;
            cout << "Deposited: " << amount << endl;
        }
        else
        {
            cout << "Invalid deposit amount!" << endl;
        }
    }

    virtual void withdraw(double amount)
    {
        if (amount > 0 && amount <= balance)
        {
            balance -= amount;
            cout << "Withdrawn: " << amount << endl;
        }
        else
        {
            cout << "Insufficient balance!" << endl;
        }
    }

    void displayAccountInfo()
    {
        cout << "\n--- Account Info ---" << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Holder Name: " << accountHolderName << endl;
        cout << "Balance: " << balance << endl;
    }

    double getBalance() { return balance; }
};

class CheckingAccount : public BankAccount
{
private:
    double overdraftLimit;

public:
    CheckingAccount(int accNo, string name, double bal, double limit)
        : BankAccount(accNo, name, bal)
    {
        overdraftLimit = limit;
    }

    void checkOverdraft(double amount)
    {
        if (amount <= balance + overdraftLimit)
        {
            balance -= amount;
            cout << "Withdrawn: " << amount << endl;
            cout << "Remaining Balance: " << balance << endl;
        }
        else
        {
            cout << " Transaction failed! Overdraft limit exceeded." << endl;
        }
    }

    void displayAccountInfo()
    {
        cout << "\n--- Checking Account Info ---" << endl;
        BankAccount::displayAccountInfo();
        cout << "Overdraft Limit: " << overdraftLimit << endl;
    }
};

int main()
{
    CheckingAccount acc(101, "Krushang", 5000, 2000);

    acc.displayAccountInfo();

    acc.deposit(1500);

    acc.checkOverdraft(6000);

    acc.checkOverdraft(3000);

    acc.displayAccountInfo();

    return 0;
}
