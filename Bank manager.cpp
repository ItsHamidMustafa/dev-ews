#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <thread>
#include <chrono>
#include <algorithm>

using namespace std;
ofstream userCreds("userCredentials.txt", ios::app), bankLogging("bankLogging.txt", ios::app);

class BankAccount {
private:
    int accountId;
    string username, password, accountType;
    double balance;

public:
    BankAccount(const string& uname, const string& pwd, const string& type, double initialBalance)
        : username(uname), password(pwd), accountType(type), balance(initialBalance) {

        srand(static_cast<unsigned>(time(0)));
        accountId = rand() % 9000 + 1000;
    }

    int getAccountId() const { return accountId; }
    string getUsername() const { return username; }
    string getPassword() const { return password; }
    string getAccountType() const { return accountType; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        balance += amount;
        system("cls");
        cout << "Deposit of $" << amount << " successful. New balance: $" << balance << endl;
    }

    void withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient funds. Withdrawal failed." << endl;
        }
        else {
            balance -= amount;
            cout << "Withdrawal of $" << amount << " successful. New balance: $" << balance << endl;
        }
    }
    void setPassword(const string& newPassword) {
        password = newPassword;
    }

    void setUsername(const string& newUsername) {
        username = newUsername;
    }

    void setAccountType(const string& newAccountType) {
        accountType = newAccountType;
    }

    void setInitialBalance(double newInitialBalance) {
        balance = newInitialBalance;
    }

    void displayMessage(const string& message, int delay = 100) {
        for (char character : message) {
            cout << character;
            this_thread::sleep_for(chrono::milliseconds(delay));
        }
    }
};

class BankManager {
private:
    vector<BankAccount> accounts;

    BankAccount* currentAccount = NULL;

    BankAccount* findAccountById(int accountId) {
        for (auto& account : accounts) {
            if (account.getAccountId() == accountId) {
                return &account;
            }
        }
        return nullptr;
    }

public:
    void displayMessage(const string& message, int delay = 30) {
        for (char character : message) {
            cout << character;
            this_thread::sleep_for(chrono::milliseconds(delay));
        }
        //cout << endl;
    }

    void signup() {
        string username, password, accountType;
        double initialBalance;

        cout << "Enter username: ";
        cin >> username;

        cout << "Enter password: ";
        cin >> password;

        while (true) {
            cout << "Enter account type (Saving/Current): ";
            cin >> accountType;

            if ((accountType == "Saving") || (accountType == "saving") || (accountType == "Current") || (accountType == "current")) {
                break;
            }
            else {
                displayMessage("You've entered the wrong option, try again with correct option: ");
                cout << endl;
            }
        }

        cout << "Enter initial balance: $";
        cin >> initialBalance;

        accounts.emplace_back(username, password, accountType, initialBalance);


        system("cls");
        displayMessage("Account created successfully. Your account ID is: ");
        cout << accounts.back().getAccountId() << endl;

        if (userCreds.is_open()) {
            userCreds << "[ ACCOUNT ] Account created successfully with the following credentials:" << "\nUsername: " << username << " ;  Password: " << password << " ; InitialBalance: $" << initialBalance << " ; AccountType: " << accountType << " ; ID: " << accounts.back().getAccountId() << endl;
        }
    }

    // void login() {
    //     int accountId;
    //     string password;
    //     cout << "Enter your account ID: ";
    //     cin >> accountId;

    //     cout << "Enter password: ";
    //     cin >> password;

    //     for (auto& account : accounts) {
    //         if (account.getAccountId() == accountId && account.getPassword() == password) {
    //             currentAccount = &account;
    //             system("cls");
    //             displayMessage("Login successful. Welcome, ");
    //             cout << currentAccount->getUsername() << "!\n";
    //             if (bankLogging.is_open()) {
    //                 bankLogging << "[ ACCOUNT ] \t" << currentAccount->getUsername() << " with account ID " << currentAccount->getAccountId() << " logged in successfully!" << endl;
    //             }
    //             return;
    //         }
    //     }

    //     displayMessage("Invalid username or password. Login failed.\n");
    // }

void login() {
    string input;
    string password;

    cout << "Enter your account ID or username: ";
    cin >> input;

    cout << "Enter password: ";
    cin >> password;

    // Try to interpret input as account ID
    bool isNumber = all_of(input.begin(), input.end(), ::isdigit);
    for (auto& account : accounts) {
        if ((isNumber && account.getAccountId() == stoi(input)) ||
            (!isNumber && account.getUsername() == input)) {
            
            if (account.getPassword() == password) {
                currentAccount = &account;
                system("cls");
                displayMessage("Login successful. Welcome, ");
                cout << currentAccount->getUsername() << "!\n";

                if (bankLogging.is_open()) {
                    bankLogging << "[ ACCOUNT ] \t" << currentAccount->getUsername()
                                << " with account ID " << currentAccount->getAccountId()
                                << " logged in successfully!" << endl;
                }
                return;
            }
        }
    }

    displayMessage("Invalid username or password. Login failed.\n");
}


    void deposit() {
        double amount;
        cout << "Enter deposit amount: $";
        cin >> amount;

        currentAccount->deposit(amount);
        if (bankLogging.is_open()) {
        bankLogging << "[ FUNDS ] \t" << currentAccount->getUsername() << " with account ID " << currentAccount->getAccountId() << " deposited $" << amount << " successfully." << endl;
        }
    }

    void withdraw(double amount) {
        cout << "Attempting to withdraw: $" << amount << " from balance: $" << currentAccount->getBalance() << endl;
        if (amount > currentAccount->getBalance()) {
            displayMessage("Insufficient funds. Withdrawal failed.");
        }
        else {
            /*double amountToDeduct;
            amountToDeduct = currentAccount->getBalance();
            amountToDeduct -= amount;*/
            currentAccount->withdraw(amount);
            //system("cls");
            //cout << "Withdrawal of $" << amount << " successful. New balance: $" << currentAccount->getBalance() << endl;
            if (bankLogging.is_open()) {
            bankLogging << "[ FUNDS ] \t" << currentAccount->getUsername() << " with account ID " << currentAccount->getAccountId() << " withdrawn $" << amount << " successfully." << endl;
            }
        }
    }



    void accountSettings() {
        cout << "Account ID: " << currentAccount->getAccountId() << endl;
        cout << "Username: " << currentAccount->getUsername() << endl;
        cout << "Password: " << currentAccount->getPassword() << endl;
        cout << "Account Type: " << currentAccount->getAccountType() << endl;
        cout << "Balance: $" << currentAccount->getBalance() << endl;
    }

    void logout() {
        displayMessage("Logging out. Goodbye, ");
        cout << currentAccount->getUsername() << "!\n";
        if (bankLogging.is_open()) {
            bankLogging << "[ ACCOUNT ] \t" << currentAccount->getUsername() << " with account ID " << currentAccount->getAccountId() << " logged out successfully!" << endl;
        }
        currentAccount = nullptr;
    }

    void displayOptions() {
        displayMessage("\n1. Deposit\n2. Withdraw\n3. Transfer\n4. Account Settings\n5. Logout\n");
    }

    void performTransaction() {
        char choice;

        do {
            displayOptions();
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
            case '1':
                deposit();
                break;
            case '2':
                double amount;
                cout << "Enter the amount to withdraw: ";
                cin >> amount;
                withdraw(amount);
                break;
            case '3':
                transferFunds();
                break;
            case '4':
                int option;
                cout << endl;
                cout << endl;
                accountSettings();

                //         < -------------- CHANGE ACCOUNT SETTINGS ---------- >

                cout << "\nDo you want to change account settings?\n1. Yes\n0. No [EXIT]" << endl;
                cin >> option;
                if (option == 1) {

                        option = 0;
                    do {
                        cout << "What setting(s) you want to change?\n1. Username\n2. Password\n3. Account Type\n4. Go back" << endl;
                        cin >> option;

                        if ((option == 1) || ( option == 2 ) || ( option == 3)) {
                            changeAccountSettings(option);
                            break;
                        }
                        else if (option == 4) {
                            system("cls");
                            break;
                        }
                        else {
                            break;
                        }
                        

                    } while (true);
                }
                else {
                    system("cls");
                    cout << "Exiting Safely...";
                }
                break;

            case '5':
                logout();
                return;

            default:
                cout << "Invalid choice. Please try again.\n";
            }
        } while (true);
    }

    void changeAccountSettings(int option) {
        string newPassword, newUsername, newAccountType;

        if (option == 1) {
            cout << "Enter a new username: ";
            cin >> newUsername;
            if (bankLogging.is_open()) {
                bankLogging << "[ ACCOUNT ]\t" << currentAccount->getUsername() << " with ID " << currentAccount->getAccountId() << " changed their name to " << newUsername << endl;
            }
            currentAccount->setUsername(newUsername);

        }
        else if (option == 2) {
            cout << "Enter a new password: ";
            cin >> newPassword;
            currentAccount->setPassword(newPassword);
        }
        else if (option == 3) {
            cout << "What should be your account's type?\n1. Current\n2. Saving\n3. Default" << endl;
            cin >> newAccountType;
            currentAccount->setAccountType(newAccountType);
        }
        else {
            cout << "We guess, a wrong option was provided!";
        }

            system("cls");
            cout << "Account settings updated successfully.\n";
    }

    void transferFunds() {
        int destinationAccountId;
        double amount;

        cout << "Enter destination account ID: ";
        cin >> destinationAccountId;

        BankAccount* destinationAccount = findAccountById(destinationAccountId);

        if (destinationAccount == nullptr) {
            cout << "Destination account not found.\n";
            return;
        }

        cout << "Enter transfer amount: $";
        cin >> amount;

        if (amount > 0 && amount <= currentAccount->getBalance()) {
            currentAccount->withdraw(amount);
            destinationAccount->deposit(amount);
            system("cls");
            if (bankLogging.is_open()) {
                bankLogging << "[ FUNDS ]\t" << currentAccount->getUsername() << " (ID " << currentAccount->getAccountId() << ") transferred $" << amount << " to " << destinationAccount->getUsername() << " (ID " << destinationAccountId << ")" << endl;
            }
            cout << "Funds transferred successfully.\n";
        }
        else {
            cout << "Invalid transfer amount or insufficient funds.\n";
        }
    }

    BankAccount* getCurrentAccount() { return currentAccount; }
};

int main() {
    BankManager bankManager;
    char choice;

    cout << "\n\n\t\t\t|---------------------------------------|\n\t\t\t|  Welcome to Bank Al-Atta\t\t|\n\t\t\t|  Enjoy a Halal Banking Experience!\t|\n\t\t\t|---------------------------------------|\n\n";

    do {
        cout << "\n1. Login\n2. Signup\n3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case '1':
            bankManager.login();
            if (bankManager.getCurrentAccount() != nullptr) {
                bankManager.performTransaction();
            }
            break;
        case '2':
            bankManager.signup();
            break;
        case '3':
            cout << "Exiting program. Have a nice day!\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != '3');

    return 0;
}
