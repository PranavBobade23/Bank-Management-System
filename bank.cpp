#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    string name;
    double balance;

public:
    BankAccount() {}

    int generateAccountNumber() {
        ifstream file("accounts.txt");

        string line;
        int lastAccNo = 1000;

        while (getline(file, line)) {
            size_t pos = line.find('|');
            int accNo = stoi(line.substr(0, pos));
            lastAccNo = accNo;
        }

        file.close();

        return lastAccNo + 1;
    }

    void createAccount() {

        accountNumber = generateAccountNumber();

        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Deposit Amount: ";
        cin >> balance;

        saveToFile();

        cout << "\n=====================================\n";
        cout << "   ACCOUNT CREATED SUCCESSFULLY\n";
        cout << "=====================================\n";
        cout << "Account Number : " << accountNumber << endl;
        cout << "Customer Name  : " << name << endl;
        cout << "Balance        : " << balance << endl;
        cout << "=====================================\n";
    }

    void saveToFile() {

        ofstream file("accounts.txt", ios::app);

        file << accountNumber
             << "|"
             << name
             << "|"
             << balance
             << endl;

        file.close();
    }

    bool searchAccount(int accNo) {

        ifstream file("accounts.txt");

        string line;

        while (getline(file, line)) {

            size_t pos1 = line.find('|');
            size_t pos2 = line.rfind('|');

            int acc = stoi(line.substr(0, pos1));

            if (acc == accNo) {

                accountNumber = acc;

                name = line.substr(
                    pos1 + 1,
                    pos2 - pos1 - 1
                );

                balance = stod(
                    line.substr(pos2 + 1)
                );

                file.close();
                return true;
            }
        }

        file.close();
        return false;
    }

    void displayAccount() {

        cout << "\n=====================================\n";
        cout << "         ACCOUNT DETAILS\n";
        cout << "=====================================\n";
        cout << "Account Number : " << accountNumber << endl;
        cout << "Customer Name  : " << name << endl;
        cout << "Balance        : " << balance << endl;
        cout << "=====================================\n";
    }

    void updateFile(int accNo, double newBalance) {

        ifstream inFile("accounts.txt");
        ofstream outFile("temp.txt");

        string line;

        while (getline(inFile, line)) {

            size_t pos1 = line.find('|');
            size_t pos2 = line.rfind('|');

            int acc = stoi(line.substr(0, pos1));

            if (acc == accNo) {

                string nm = line.substr(
                    pos1 + 1,
                    pos2 - pos1 - 1
                );

                outFile << acc
                        << "|"
                        << nm
                        << "|"
                        << newBalance
                        << endl;
            }
            else {
                outFile << line << endl;
            }
        }

        inFile.close();
        outFile.close();

        remove("accounts.txt");
        rename("temp.txt", "accounts.txt");
    }

    void deposit(int accNo) {

        if (!searchAccount(accNo)) {
            cout << "\nAccount Not Found!\n";
            return;
        }

        double amount;

        cout << "Enter Deposit Amount: ";
        cin >> amount;

        if (amount <= 0) {
            cout << "Invalid Amount!\n";
            return;
        }

        balance += amount;

        updateFile(accNo, balance);

        cout << "\nDeposit Successful!\n";
        cout << "Updated Balance : "
             << balance << endl;
    }

    void withdraw(int accNo) {

        if (!searchAccount(accNo)) {
            cout << "\nAccount Not Found!\n";
            return;
        }

        double amount;

        cout << "Enter Withdrawal Amount: ";
        cin >> amount;

        if (amount <= 0) {
            cout << "Invalid Amount!\n";
            return;
        }

        if (amount > balance) {
            cout << "\nInsufficient Balance!\n";
            return;
        }

        balance -= amount;

        updateFile(accNo, balance);

        cout << "\nWithdrawal Successful!\n";
        cout << "Remaining Balance : "
             << balance << endl;
    }

    void checkBalance(int accNo) {

        if (!searchAccount(accNo)) {
            cout << "\nAccount Not Found!\n";
            return;
        }

        cout << "\nCurrent Balance : "
             << balance << endl;
    }
};

int main() {

    BankAccount account;

    int choice;

    do {

        cout << "\n";
        cout << "=====================================\n";
        cout << "      BANK MANAGEMENT SYSTEM\n";
        cout << "=====================================\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. View Account Details\n";
        cout << "6. Exit\n";
        cout << "=====================================\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        int accNo;

        switch (choice) {

        case 1:
            account.createAccount();
            break;

        case 2:
            cout << "Enter Account Number: ";
            cin >> accNo;
            account.deposit(accNo);
            break;

        case 3:
            cout << "Enter Account Number: ";
            cin >> accNo;
            account.withdraw(accNo);
            break;

        case 4:
            cout << "Enter Account Number: ";
            cin >> accNo;
            account.checkBalance(accNo);
            break;

        case 5:
            cout << "Enter Account Number: ";
            cin >> accNo;

            if (account.searchAccount(accNo))
                account.displayAccount();
            else
                cout << "\nAccount Not Found!\n";

            break;

        case 6:
            cout << "\nThank You For Using Our Bank!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}