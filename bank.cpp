#include <iostream>
#include <fstream>
using namespace std;

class BankAccount {
private:
    int accNo;
    char name[50];
    float balance;

public:
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accNo;

        cout << "Enter Customer Name: ";
        cin >> name;

        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void displayAccount() {
        cout << "\nAccount Number : " << accNo;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance        : " << balance << endl;
    }

    void deposit() {
        float amt;
        cout << "Enter Amount to Deposit: ";
        cin >> amt;
        balance += amt;
        cout << "Amount Deposited Successfully!\n";
    }

    void withdraw() {
        float amt;
        cout << "Enter Amount to Withdraw: ";
        cin >> amt;

        if (amt > balance) {
            cout << "Insufficient Balance!\n";
        } else {
            balance -= amt;
            cout << "Withdrawal Successful!\n";
        }
    }

    int getAccNo() {
        return accNo;
    }
};

void writeAccount() {
    BankAccount acc;
    ofstream outFile("bank.dat", ios::binary | ios::app);

    acc.createAccount();
    outFile.write(reinterpret_cast<char*>(&acc), sizeof(acc));

    outFile.close();

    cout << "Account Created Successfully!\n";
}

void displayAll() {
    BankAccount acc;
    ifstream inFile("bank.dat", ios::binary);

    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(acc))) {
        acc.displayAccount();
    }

    inFile.close();
}

int main() {
    int choice;

    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. Display All Accounts";
        cout << "\n3. Exit";
        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                writeAccount();
                break;

            case 2:
                displayAll();
                break;

            case 3:
                cout << "Thank You!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while(choice != 3);

    return 0;
}
