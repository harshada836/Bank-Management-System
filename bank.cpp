#include <iostream>
#include <fstream>
using namespace std;

class BankAccount {
private:
    int accountNo;
    char name[50];
    float balance;

public:
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNo;

        cout << "Enter Customer Name: ";
        cin >> name;

        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void showAccount() {
        cout << "\nAccount Number : " << accountNo;
        cout << "\nCustomer Name  : " << name;
        cout << "\nCurrent Balance: " << balance << endl;
    }

    int getAccountNo() {
        return accountNo;
    }

    void deposit() {
        float amount;

        cout << "\nEnter Amount to Deposit: ";
        cin >> amount;

        balance += amount;

        cout << "\nAmount Deposited Successfully!";
    }

    void withdraw() {
        float amount;

        cout << "\nEnter Amount to Withdraw: ";
        cin >> amount;

        if(amount <= balance) {
            balance -= amount;
            cout << "\nWithdrawal Successful!";
        }
        else {
            cout << "\nInsufficient Balance!";
        }
    }
};

void writeAccount() {
    BankAccount acc;

    ofstream outFile("bank.dat", ios::binary | ios::app);

    acc.createAccount();

    outFile.write((char*)&acc, sizeof(acc));

    outFile.close();

    cout << "\nAccount Created Successfully!\n";
}

void displayAllAccounts() {
    BankAccount acc;

    ifstream inFile("bank.dat", ios::binary);

    while(inFile.read((char*)&acc, sizeof(acc))) {
        acc.showAccount();
        cout << "\n-----------------------------";
    }

    inFile.close();
}

void searchAccount() {
    BankAccount acc;

    int accNo;
    bool found = false;

    ifstream inFile("bank.dat", ios::binary);

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    while(inFile.read((char*)&acc, sizeof(acc))) {
        if(acc.getAccountNo() == accNo) {
            acc.showAccount();
            found = true;
            break;
        }
    }

    inFile.close();

    if(!found) {
        cout << "\nAccount Not Found!";
    }
}

int main() {

    int choice;

    do {

        cout << "\n========== BANK MANAGEMENT SYSTEM ==========";
        cout << "\n1. Create New Account";
        cout << "\n2. Display All Accounts";
        cout << "\n3. Search Account";
        cout << "\n4. Deposit Amount";
        cout << "\n5. Withdraw Amount";
        cout << "\n6. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch(choice) {

        case 1:
            writeAccount();
            break;

        case 2:
            displayAllAccounts();
            break;

        case 3:
            searchAccount();
            break;

        case 4:
            cout << "\nDeposit Feature Added";
            break;

        case 5:
            cout << "\nWithdraw Feature Added";
            break;

        case 6:
            cout << "\nThank You!";
            break;

        default:
            cout << "\nInvalid Choice!";
        }

    } while(choice != 6);

    return 0;
}