#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>
using namespace std;

class Account {
protected:
    int accNumber;
    string name;
    double balance;

public:
    Account() : accNumber(0), balance(0.0) {}
    Account(int accNo, string n, double bal) : accNumber(accNo), name(n), balance(bal) {}

    virtual void deposit(double amount) {
        balance += amount;
        cout << "Deposited: " << amount << " | New Balance: " << balance << endl;
    }

    virtual void withdraw(double amount) {
        if (amount > balance)
            cout << "Insufficient Balance!" << endl;
        else {
            balance -= amount;
            cout << "Withdrawn: " << amount << " | New Balance: " << balance << endl;
        }
    }

    virtual void display() const {
        cout << left << setw(10) << accNumber
             << setw(20) << name
             << setw(10) << balance << endl;
    }

    int getAccNumber() const { return accNumber; }
    string getName() const { return name; }
    double getBalance() const { return balance; }
    virtual string getType() const = 0;
};

class SavingsAccount : public Account {
public:
    SavingsAccount(int accNo, string n, double bal) : Account(accNo, n, bal) {}

    void withdraw(double amount) override {
        if (amount > balance - 500)
            cout << "Minimum balance of 500 must be maintained!" << endl;
        else {
            balance -= amount;
            cout << "Withdrawn: " << amount << " | New Balance: " << balance << endl;
        }
    }

    string getType() const override { return "Savings"; }
};

class CurrentAccount : public Account {
public:
    CurrentAccount(int accNo, string n, double bal) : Account(accNo, n, bal) {}

    void withdraw(double amount) override {
        if (amount > balance + 10000)
            cout << "Overdraft limit exceeded!" << endl;
        else {
            balance -= amount;
            cout << "Withdrawn: " << amount << " | New Balance: " << balance << endl;
        }
    }

    string getType() const override { return "Current"; }
};

class Bank {
    vector<Account*> accounts;

public:
    ~Bank() {
        for (auto acc : accounts) delete acc;
    }

    void loadData() {
        ifstream fin("accounts.txt");
        if (!fin) return;

        int accNo;
        string name, type;
        double balance;
        while (fin >> accNo >> name >> type >> balance) {
            if (type == "Savings")
                accounts.push_back(new SavingsAccount(accNo, name, balance));
            else
                accounts.push_back(new CurrentAccount(accNo, name, balance));
        }
        fin.close();
    }

    void saveData() {
        ofstream fout("accounts.txt");
        for (auto acc : accounts)
            fout << acc->getAccNumber() << " "
                 << acc->getName() << " "
                 << acc->getType() << " "
                 << acc->getBalance() << endl;
        fout.close();
    }

    void createAccount() {
        int accNo;
        string name, type;
        double initialBal;

        cout << "Enter Account Number: ";
        while (!(cin >> accNo)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Enter a valid account number: ";
        }
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Account Type (Savings/Current): ";
        cin >> type;

        cout << "Enter Initial Balance: ";
        while (!(cin >> initialBal)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Enter a valid balance: ";
        }

        transform(type.begin(), type.end(), type.begin(), ::tolower);

        if (type == "savings")
            accounts.push_back(new SavingsAccount(accNo, name, initialBal));
        else
            accounts.push_back(new CurrentAccount(accNo, name, initialBal));

        cout << "Account Created Successfully!" << endl;
    }

    Account* findAccount(int accNo) {
        for (auto acc : accounts)
            if (acc->getAccNumber() == accNo)
                return acc;
        return nullptr;
    }

    void depositMoney() {
        int accNo;
        double amount;
        cout << "Enter Account Number: ";
        cin >> accNo;
        Account* acc = findAccount(accNo);
        if (acc) {
            cout << "Enter Amount to Deposit: ";
            cin >> amount;
            acc->deposit(amount);
        } else
            cout << "Account Not Found!" << endl;
    }

    void withdrawMoney() {
        int accNo;
        double amount;
        cout << "Enter Account Number: ";
        cin >> accNo;
        Account* acc = findAccount(accNo);
        if (acc) {
            cout << "Enter Amount to Withdraw: ";
            cin >> amount;
            acc->withdraw(amount);
        } else
            cout << "Account Not Found!" << endl;
    }

    void displayAllAccounts() const {
        cout << left << setw(10) << "Acc No"
             << setw(20) << "Name"
             << setw(10) << "Balance" << endl;
        cout << "---------------------------------------------" << endl;
        for (auto acc : accounts)
            acc->display();
    }
};

int main() {
    Bank bank;
    bank.loadData();
    int choice;

    do {
        cout << "\n========= SMART BANKING MANAGEMENT SYSTEM =========" << endl;
        cout << "1. Create New Account" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. Display All Accounts" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        }

        switch (choice) {
            case 1: bank.createAccount(); break;
            case 2: bank.depositMoney(); break;
            case 3: bank.withdrawMoney(); break;
            case 4: bank.displayAllAccounts(); break;
            case 5:
                bank.saveData();
                cout << "Data Saved Successfully! Exiting..." << endl;
                break;
            default: cout << "Invalid choice! Try again." << endl;
        }
    } while (choice != 5);

    return 0;
}