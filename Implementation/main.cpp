// =============================================================
//  Bank Account Management System Using Singly Linked Lists
//  Data Structures and Algorithms - Mini Project (C++)
//
//  Two singly linked lists are implemented by hand:
//    1. Main list        : Account nodes      (Bank::head)
//    2. Transaction list : Transaction nodes  (Account::transHead)
//  No arrays or built-in lists (std::list, std::vector) are used
//  to store accounts or transactions.
// =============================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cstdlib>

using namespace std;

// -------------------------------------------------------------
// Transaction node (one deposit or withdrawal)
// -------------------------------------------------------------
class Transaction {
public:
    string type;           // "Deposit" or "Withdrawal"
    double amount;         // transaction amount
    double balanceAfter;   // account balance after this transaction
    Transaction* next;     // pointer to the next transaction node

    Transaction(string t, double a, double b) {
        type = t;
        amount = a;
        balanceAfter = b;
        next = nullptr;
    }
};

// -------------------------------------------------------------
// Account node (one bank account)
// Each account owns its own transaction linked list.
// -------------------------------------------------------------
class Account {
public:
    int accountNumber;
    string customerName;
    double balance;
    Transaction* transHead;   // head of this account's transaction list
    Account* next;            // pointer to the next account node

    Account(int number, string name, double initialBalance) {
        accountNumber = number;
        customerName = name;
        balance = initialBalance;
        transHead = nullptr;
        next = nullptr;
    }

    // Insert a new transaction node at the END of the transaction list
    void addTransaction(string type, double amount) {
        Transaction* newT = new Transaction(type, amount, balance);

        if (transHead == nullptr) {          // list is empty
            transHead = newT;
        } else {                             // walk to the last node
            Transaction* t = transHead;
            while (t->next != nullptr) {
                t = t->next;
            }
            t->next = newT;
        }
    }

    // Traverse the transaction list and print every transaction
    void printTransactions() {
        if (transHead == nullptr) {
            cout << "No transactions.\n";
            return;
        }

        cout << left << setw(5) << "No." << setw(14) << "Type"
             << right << setw(12) << "Amount" << setw(16) << "Balance After" << "\n";
        cout << string(47, '-') << "\n";

        int count = 1;
        Transaction* t = transHead;
        while (t != nullptr) {
            cout << left << setw(5) << count << setw(14) << t->type
                 << right << setw(12) << t->amount << setw(16) << t->balanceAfter << "\n";
            t = t->next;
            count++;
        }
    }

    // Delete every transaction node (free memory)
    void clearTransactions() {
        while (transHead != nullptr) {
            Transaction* temp = transHead;
            transHead = transHead->next;
            delete temp;
        }
    }
};

// -------------------------------------------------------------
// Input helpers: keep asking until the user types a valid number
// -------------------------------------------------------------
int readInt(string prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) exit(0);   // input ended
        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(string prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) exit(0);
        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// -------------------------------------------------------------
// Bank: manages the main linked list of accounts
// -------------------------------------------------------------
class Bank {
private:
    Account* head;   // first account node

public:
    Bank() {
        head = nullptr;
    }

    // Destructor: free all accounts and their transactions
    ~Bank() {
        while (head != nullptr) {
            Account* temp = head;
            head = head->next;
            temp->clearTransactions();
            delete temp;
        }
    }

    // Linear search for an account by its number
    Account* findAccount(int number) {
        Account* current = head;
        while (current != nullptr) {
            if (current->accountNumber == number) {
                return current;
            }
            current = current->next;
        }
        return nullptr;   // not found
    }

    // 1. Open a new account (insert at the END of the main list)
    void openAccount() {
        int number = readInt("Enter account number: ");
        if (number <= 0) {
            cout << "Invalid account number. It must be a positive number.\n";
            return;
        }
        if (findAccount(number) != nullptr) {
            cout << "Account number already exists.\n";
            return;
        }

        string name;
        cout << "Enter customer name: ";
        getline(cin, name);
        if (name.empty()) {
            cout << "Name cannot be empty.\n";
            return;
        }

        double initialBalance = readDouble("Enter initial balance: ");
        if (initialBalance < 0) {
            cout << "Initial balance cannot be negative.\n";
            return;
        }

        Account* newNode = new Account(number, name, initialBalance);

        if (head == nullptr) {            // list is empty
            head = newNode;
        } else {                          // walk to the last node
            Account* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        cout << "Account created successfully.\n";
    }

    // 2. Deposit money
    void deposit() {
        int number = readInt("Enter account number: ");
        Account* acc = findAccount(number);
        if (acc == nullptr) {
            cout << "Account not found.\n";
            return;
        }

        double amount = readDouble("Enter deposit amount: ");
        if (amount <= 0) {
            cout << "Invalid amount. It must be greater than 0.\n";
            return;
        }

        acc->balance += amount;
        acc->addTransaction("Deposit", amount);
        cout << "Deposit successful. New balance: " << acc->balance << "\n";
    }

    // 3. Withdraw money
    void withdraw() {
        int number = readInt("Enter account number: ");
        Account* acc = findAccount(number);
        if (acc == nullptr) {
            cout << "Account not found.\n";
            return;
        }

        double amount = readDouble("Enter withdrawal amount: ");
        if (amount <= 0) {
            cout << "Invalid amount. It must be greater than 0.\n";
            return;
        }
        if (amount > acc->balance) {
            cout << "Insufficient balance. Current balance: " << acc->balance << "\n";
            return;
        }

        acc->balance -= amount;
        acc->addTransaction("Withdrawal", amount);
        cout << "Withdrawal successful. New balance: " << acc->balance << "\n";
    }

    // 4. Check account balance
    void checkBalance() {
        int number = readInt("Enter account number: ");
        Account* acc = findAccount(number);
        if (acc == nullptr) {
            cout << "Account not found.\n";
            return;
        }
        cout << "Account Number : " << acc->accountNumber << "\n";
        cout << "Customer Name  : " << acc->customerName << "\n";
        cout << "Balance        : " << acc->balance << "\n";
    }

    // 5. Display account statement (account info + transaction list)
    void displayStatement() {
        int number = readInt("Enter account number: ");
        Account* acc = findAccount(number);
        if (acc == nullptr) {
            cout << "Account not found.\n";
            return;
        }
        cout << "\n----------- ACCOUNT STATEMENT -----------\n";
        cout << "Account Number : " << acc->accountNumber << "\n";
        cout << "Customer Name  : " << acc->customerName << "\n";
        cout << "Balance        : " << acc->balance << "\n\n";
        acc->printTransactions();
    }

    // 6. Close an account (delete a node: first, middle or last)
    void closeAccount() {
        if (head == nullptr) {
            cout << "No accounts found.\n";
            return;
        }

        int number = readInt("Enter account number to close: ");
        Account* temp = nullptr;

        if (head->accountNumber == number) {
            // Case 1: delete the FIRST node
            temp = head;
            head = head->next;
        } else {
            // Case 2 and 3: search with prev and current
            Account* prev = head;
            Account* current = head->next;
            while (current != nullptr && current->accountNumber != number) {
                prev = current;
                current = current->next;
            }

            if (current == nullptr) {
                cout << "Account not found.\n";
                return;
            }

            // MIDDLE node: prev skips over current
            // LAST node  : current->next is nullptr, so prev becomes the new last node
            prev->next = current->next;
            temp = current;
        }

        temp->clearTransactions();   // free this account's transaction list
        delete temp;                 // free the account node
        cout << "Account " << number << " closed successfully.\n";
    }

    // 7. Display all accounts (traverse the main list)
    void displayAll() {
        if (head == nullptr) {
            cout << "No accounts found.\n";
            return;
        }

        cout << left << setw(12) << "Acc. No." << setw(25) << "Customer Name"
             << right << setw(12) << "Balance" << "\n";
        cout << string(49, '-') << "\n";

        Account* current = head;
        while (current != nullptr) {
            cout << left << setw(12) << current->accountNumber << setw(25) << current->customerName
                 << right << setw(12) << current->balance << "\n";
            current = current->next;
        }
    }
};

// -------------------------------------------------------------
// Main menu
// -------------------------------------------------------------
void showMenu() {
    cout << "\n========================================\n";
    cout << "    BANK ACCOUNT MANAGEMENT SYSTEM\n";
    cout << "========================================\n";
    cout << "1. Open a New Account\n";
    cout << "2. Deposit Money\n";
    cout << "3. Withdraw Money\n";
    cout << "4. Check Account Balance\n";
    cout << "5. Display Account Statement\n";
    cout << "6. Close a Bank Account\n";
    cout << "7. Display All Accounts\n";
    cout << "8. Exit\n";
    cout << "========================================\n";
}

int main() {
    Bank bank;
    int choice;

    cout << fixed << setprecision(2);   // show money with 2 decimals

    do {
        showMenu();
        choice = readInt("Enter your choice: ");
        cout << "\n";

        switch (choice) {
            case 1: bank.openAccount();      break;
            case 2: bank.deposit();          break;
            case 3: bank.withdraw();         break;
            case 4: bank.checkBalance();     break;
            case 5: bank.displayStatement(); break;
            case 6: bank.closeAccount();     break;
            case 7: bank.displayAll();       break;
            case 8: cout << "Thank you for using the system. Goodbye!\n"; break;
            default: cout << "Invalid choice. Please enter a number from 1 to 8.\n";
        }
    } while (choice != 8);

    return 0;   // Bank destructor frees all nodes here
}
