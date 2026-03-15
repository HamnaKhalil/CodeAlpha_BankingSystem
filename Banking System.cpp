#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Transaction Class
class Transaction {
public:
    string type;
    double amount;

    Transaction(string t, double a) {
        type = t;
        amount = a;
    }

    void showTransaction() {
        cout << type << " : Rs. " << amount << endl;
    }
};

// Account Class
class Account {
private:
    int accountNumber;
    double balance;
    vector<Transaction> history;

public:
    Account(int accNo, double bal = 0) {
        accountNumber = accNo;
        balance = bal;
    }

    int getAccountNumber() {
        return accountNumber;
    }

    double getBalance() {
        return balance;
    }

    void deposit(double amount) {
        balance += amount;
        history.push_back(Transaction("Deposit", amount));
        cout << "Deposit successful!\n";
    }

    void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            history.push_back(Transaction("Withdraw", amount));
            cout << "Withdrawal successful!\n";
        } else {
            cout << "Insufficient balance!\n";
        }
    }

    void transfer(Account &receiver, double amount) {
        if (amount <= balance) {
            balance -= amount;
            receiver.balance += amount;

            history.push_back(Transaction("Transfer Sent", amount));
            receiver.history.push_back(Transaction("Transfer Received", amount));

            cout << "Transfer successful!\n";
        } else {
            cout << "Insufficient balance!\n";
        }
    }

    void showTransactions() {
        cout << "\nTransaction History:\n";
        for (auto t : history) {
            t.showTransaction();
        }
    }

    void showAccountInfo() {
        cout << "\nAccount Number: " << accountNumber << endl;
        cout << "Balance: Rs. " << balance << endl;
    }
};

// Customer Class
class Customer {
private:
    string name;
    Account account;

public:
    Customer(string n, int accNo, double bal = 0) : account(accNo, bal) {
        name = n;
    }

    Account& getAccount() {
        return account;
    }

    void showCustomerInfo() {
        cout << "\nCustomer Name: " << name << endl;
        account.showAccountInfo();
    }
};

// Main Program
int main() {
    Customer c1("Ali", 1001, 5000);
    Customer c2("Ahmed", 1002, 3000);

    int choice;
    double amount;

    do {
        cout << "\n===== Banking System =====\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Transfer\n";
        cout << "4. Show Account Info\n";
        cout << "5. Show Transactions\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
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
            
                c1.showCustomerInfo();
                c2.showCustomerInfo();
                break;

            case 5:
                c1.getAccount().showTransactions();
                break;

            case 6:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while(choice != 6);

    return 0;
}