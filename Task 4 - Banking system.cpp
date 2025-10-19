#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <ctime>
using namespace std;

// --------------------- CLASS DEFINITIONS ---------------------

class Transaction {
public:
    string type;
    double amount;
    string timestamp;

    Transaction() {}
    Transaction(string t, double a, string time) {
        type = t;
        amount = a;
        timestamp = time;
    }

    string toText() {
        stringstream ss;
        ss << type << " of " << amount << " on " << timestamp;
        return ss.str();
    }
};

class Account {
private:
    double balance;
    string accNumber;
    string transactionHistory;

public:
    Account() {
        balance = 0.0;
        accNumber = "0000";
        transactionHistory = "";
    }

    Account(string accNum, double bal = 0.0) {
        accNumber = accNum;
        balance = bal;
        transactionHistory = "";
    }

    string getAccountNumber() {
        return accNumber;
    }

    double getBalance() {
        return balance;
    }

    string getCurrentTime() {
        time_t now = time(0);
        char* dt = ctime(&now);
        string result = "";
        for (int i = 0; dt[i] != '\0'; i++) {
            if (dt[i] != '\n')
                result += dt[i];
        }
        return result;
    }

    void deposit(double amt) {
        if (amt <= 0) {
            cout << "Invalid deposit amount!\n";
            return;
        }
        balance += amt;
        Transaction t("Deposit", amt, getCurrentTime());
        transactionHistory += t.toText() + "\n";
        cout << "Deposit successful! New balance: " << balance << endl;
    }

    void withdraw(double amt) {
        if (amt <= 0 || amt > balance) {
            cout << "Invalid withdrawal amount!\n";
            return;
        }
        balance -= amt;
        Transaction t("Withdrawal", amt, getCurrentTime());
        transactionHistory += t.toText() + "\n";
        cout << "Withdrawal successful! New balance: " << balance << endl;
    }

    void transfer(Account &receiver, double amt) {
        if (amt <= 0 || amt > balance) {
            cout << "Invalid transfer amount!\n";
            return;
        }
        balance -= amt;
        receiver.balance += amt;
        Transaction t1("Transfer Sent", amt, getCurrentTime());
        Transaction t2("Transfer Received", amt, getCurrentTime());
        transactionHistory += t1.toText() + "\n";
        receiver.transactionHistory += t2.toText() + "\n";
        cout << "Transfer successful! New balance: " << balance << endl;
    }

    void showHistory() {
        if (transactionHistory == "")
            cout << "No transactions yet.\n";
        else
            cout << "Transaction History:\n" << transactionHistory;
    }
};

class Customer {
private:
    string name;
    Account account;

public:
    Customer() {}
    Customer(string n, string accNum) {
        name = n;
        account = Account(accNum);
    }

    void displayInfo() {
        cout << "Customer: " << name << "\nAccount No: " << account.getAccountNumber()
             << "\nBalance: " << account.getBalance() << endl;
    }

    Account& getAccount() {
        return account;
    }
};

// --------------------- MAIN FUNCTION ---------------------

int main() {
    cout << "===== SIMPLE BANKING SYSTEM =====" << endl;

    Customer c1("Alice", "AC1001");
    Customer c2("Bob", "AC1002");

    int choice;
    double amount;

    while (true) {
        cout << "\n1. Deposit (Alice)"
             << "\n2. Withdraw (Alice)"
             << "\n3. Transfer (Alice -> Bob)"
             << "\n4. View Alice Account"
             << "\n5. View Bob Account"
             << "\n6. Exit"
             << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter deposit amount: ";
            cin >> amount;
            c1.getAccount().deposit(amount);
            break;

        case 2:
            cout << "Enter withdrawal amount: ";
            cin >> amount;
            c1.getAccount().withdraw(amount);
            break;

        case 3:
            cout << "Enter transfer amount: ";
            cin >> amount;
            c1.getAccount().transfer(c2.getAccount(), amount);
            break;

        case 4:
            c1.displayInfo();
            c1.getAccount().showHistory();
            break;

        case 5:
            c2.displayInfo();
            c2.getAccount().showHistory();
            break;

        case 6:
            cout << "Exiting system. Goodbye!" << endl;
            return 0;

        default:
            cout << "Invalid choice!" << endl;
        }
    }

    return 0;
}

