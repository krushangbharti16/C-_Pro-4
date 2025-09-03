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

    virtual void deposit(double amount)
    {
        if (amount > 0)
        {
            balance += amount;
            cout << "Deposited: " << amount << endl;
        }
        else
        {
            cout << "Invalid deposit!" << endl;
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

    virtual void displayAccountInfo()
    {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Holder Name: " << accountHolderName << endl;
        cout << "Balance: " << balance << endl;
    }

    virtual void calculateInterest()
    {
        cout << "No interest for base account." << endl;
    }

    double getBalance() { return balance; }
};

class SavingsAccount : public BankAccount
{
private:
    double interestRate;

public:
    SavingsAccount(int accNo, string name, double bal, double rate)
        : BankAccount(accNo, name, bal)
    {
        interestRate = rate;
    }

    void calculateInterest() override
    {
        double interest = balance * (interestRate / 100);
        cout << "Interest Earned: " << interest << endl;
    }

    void displayAccountInfo() override
    {
        cout << "[Savings Account]\n";
        BankAccount::displayAccountInfo();
        cout << "Interest Rate: " << interestRate << "%" << endl;
    }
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

    void withdraw(double amount) override
    {
        if (amount <= balance + overdraftLimit)
        {
            balance -= amount;
            cout << "Withdrawn: " << amount << endl;
        }
        else
        {
            cout << "Overdraft limit exceeded!" << endl;
        }
    }

    void displayAccountInfo() override
    {
        cout << "[Checking Account]\n";
        BankAccount::displayAccountInfo();
        cout << "Overdraft Limit: " << overdraftLimit << endl;
    }
};

class FixedDepositAccount : public BankAccount
{
private:
    int term;
    double interestRate;

public:
    FixedDepositAccount(int accNo, string name, double bal, int t, double rate)
        : BankAccount(accNo, name, bal)
    {
        term = t;
        interestRate = rate;
    }

    void calculateInterest() override
    {
        double interest = balance * (interestRate / 100) * (term / 12.0);
        cout << "Fixed Deposit Interest: " << interest << endl;
    }

    void displayAccountInfo() override
    {
        cout << "[Fixed Deposit Account]\n";
        BankAccount::displayAccountInfo();
        cout << "Term: " << term << " months" << endl;
        cout << "Interest Rate: " << interestRate << "%" << endl;
    }
};

int main()
{
    BankAccount *acc = nullptr;
    int choice;

    do
    {
        cout << "\n=== Bank Menu ===\n";
        cout << "1. Create Savings Account\n";
        cout << "2. Create Checking Account\n";
        cout << "3. Create Fixed Deposit Account\n";
        cout << "4. Deposit\n";
        cout << "5. Withdraw\n";
        cout << "6. Display Account Info\n";
        cout << "7. Calculate Interest\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            int no;
            string name;
            double bal, rate;
            cout << "Enter AccNo, Name, Balance, InterestRate: ";
            cin >> no >> name >> bal >> rate;
            acc = new SavingsAccount(no, name, bal, rate);
        }
        else if (choice == 2)
        {
            int no;
            string name;
            double bal, limit;
            cout << "Enter AccNo, Name, Balance, OverdraftLimit: ";
            cin >> no >> name >> bal >> limit;
            acc = new CheckingAccount(no, name, bal, limit);
        }
        else if (choice == 3)
        {
            int no, term;
            string name;
            double bal, rate;
            cout << "Enter AccNo, Name, Balance, Term(months), InterestRate: ";
            cin >> no >> name >> bal >> term >> rate;
            acc = new FixedDepositAccount(no, name, bal, term, rate);
        }
        else if (choice == 4 && acc != nullptr)
        {
            double amt;
            cout << "Enter amount to deposit: ";
            cin >> amt;
            acc->deposit(amt);
        }
        else if (choice == 5 && acc != nullptr)
        {
            double amt;
            cout << "Enter amount to withdraw: ";
            cin >> amt;
            acc->withdraw(amt);
        }
        else if (choice == 6 && acc != nullptr)
        {
            acc->displayAccountInfo();
        }
        else if (choice == 7 && acc != nullptr)
        {
            acc->calculateInterest();
        }
        else if (choice == 8)
        {
            cout << "Exiting...\n";
        }
        else
        {
            cout << "Invalid choice or no account created yet.\n";
        }

    } while (choice != 8);

    delete acc;
    return 0;
}
