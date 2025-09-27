#include <iostream>
#include <limits>
using namespace std;

double readPositiveAmount(const string& prompt) {
    double amount;
    while (true) {
        cout << prompt;
        if (cin >> amount && amount > 0) {
            return amount;
        }
        cout << "Please enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void showMenu() {
    cout << "\n===================================\n";
    cout << "              ATM MENU             \n";
    cout << "===================================\n";
    cout << "1) Check Balance\n";
    cout << "2) Deposit\n";
    cout << "3) Withdraw\n";
    cout << "4) Change PIN\n";
    cout << "5) Logout / Exit\n";
    cout << "Choose (1-5): ";
}

int main() {
    int pin = 1234;
    int attempts = 3;
    double balance = 1000.0;

    cout << "========================================\n";
    cout << "             Simple C++ ATM             \n";
    cout << "========================================\n";

    while (attempts > 0) {
        cout << "Enter 4-digit PIN: ";
        int inputPin;

        if (!(cin >> inputPin)) {
            cout << "Invalid input. Numbers only.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (inputPin == pin) {
            cout << "Login successful. Welcome!\n";
            break;
        } else {
            attempts--;
            if (attempts == 0) {
                cout << "Too many wrong attempts. Card blocked.\n";
                return 0;
            }
            cout << "Wrong PIN. Attempts left: " << attempts << "\n";
        }
    }

    while (true) {
        showMenu();
        int choice;
        if (!(cin >> choice)) {
            cout << "Please enter a number between 1 and 5.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {
            cout << "Your current balance is: $" << balance << "\n";
        } 
        else if (choice == 2) {
            double amount = readPositiveAmount("Enter amount to deposit: $");
            balance += amount;
            cout << "Deposit successful. New balance: $" << balance << "\n";
        } 
        else if (choice == 3) {
            double amount = readPositiveAmount("Enter amount to withdraw: $");
            if (amount > balance) {
                cout << "Insufficient funds. Your balance is: $" << balance << "\n";
            } else {
                balance -= amount;
                cout << "Please take your cash. New balance: $" << balance << "\n";
            }
        } 
        else if (choice == 4) {
            int oldPin;
            cout << "Enter current PIN: ";
            if (!(cin >> oldPin)) {
                cout << "Invalid input.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (oldPin != pin) {
                cout << "Wrong current PIN.\n";
                continue;
            }

            int newPin, confirmPin;
            cout << "Enter new 4-digit PIN: ";
            if (!(cin >> newPin) || newPin < 0 || newPin > 9999) {
                cout << "Invalid new PIN.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            cout << "Confirm new PIN: ";
            if (!(cin >> confirmPin)) {
                cout << "Invalid input.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (newPin == confirmPin) {
                pin = newPin;
                cout << "PIN changed successfully.\n";
            } else {
                cout << "PINs do not match.\n";
            }
        } 
        else if (choice == 5) {
            cout << "Thank you for using our ATM. Goodbye!\n";
            break;
        } 
        else {
            cout << "Invalid option. Please choose between 1 and 5.\n";
        }
    }

    return 0;
}
