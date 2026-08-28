/*
 * CodeAlpha_BankingSystem
 * Task 4: Banking System
 *
 * Classes:
 *   - Transaction : records a single deposit/withdrawal/transfer event
 *   - Account     : holds balance, owns a transaction history
 *   - Customer    : holds personal details and owns one or more accounts
 *   - Bank        : manages all customers/accounts, provides the menu operations
 */

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <limits>
#include <algorithm>
#include <cstring>

using namespace std;

// ---------------- Transaction ----------------
class Transaction {
public:
    string type;      // "Deposit", "Withdrawal", "Transfer Out", "Transfer In"
    double amount;
    double balanceAfter;
    string timestamp;

    Transaction(string type, double amount, double balanceAfter)
        : type(move(type)), amount(amount), balanceAfter(balanceAfter) {
        timestamp = currentTime();
    }

    static string currentTime() {
        time_t now = time(nullptr);
        char buf[26];
        // ctime_r style formatting, trim trailing newline
        strncpy(buf, ctime(&now), 25);
        buf[24] = '\0';
        return string(buf);
    }

    void print() const {
        cout << left << setw(14) << type
             << setw(12) << fixed << setprecision(2) << amount
             << setw(14) << balanceAfter
             << timestamp << "\n";
    }
};

// ---------------- Account ----------------
class Account {
private:
    static int nextAccountNumber;
    int accountNumber;
    double balance;
    vector<Transaction> history;

public:
    explicit Account(double openingBalance = 0.0) {
        accountNumber = nextAccountNumber++;
        balance = openingBalance;
        if (openingBalance > 0) {
            history.emplace_back("Deposit", openingBalance, balance);
        }
    }

    int getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }

    bool deposit(double amount) {
        if (amount <= 0) return false;
        balance += amount;
        history.emplace_back("Deposit", amount, balance);
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        history.emplace_back("Withdrawal", amount, balance);
        return true;
    }

    // Used internally by Bank::transfer to record the two legs of a transfer
    void recordTransferOut(double amount) {
        balance -= amount;
        history.emplace_back("Transfer Out", amount, balance);
    }

    void recordTransferIn(double amount) {
        balance += amount;
        history.emplace_back("Transfer In", amount, balance);
    }

    void printHistory(int limit = 0) const {
        if (history.empty()) {
            cout << "  No transactions yet.\n";
            return;
        }
        cout << left << setw(14) << "Type" << setw(12) << "Amount"
             << setw(14) << "Balance" << "Date/Time" << "\n";
        cout << string(60, '-') << "\n";

        int start = 0;
        if (limit > 0 && (int)history.size() > limit) {
            start = (int)history.size() - limit;
        }
        for (int i = start; i < (int)history.size(); i++) {
            history[i].print();
        }
    }
};
int Account::nextAccountNumber = 1001;

// ---------------- Customer ----------------
class Customer {
private:
    static int nextCustomerId;
    int customerId;
    string name;
    vector<Account> accounts;

public:
    Customer(string name) : name(move(name)) {
        customerId = nextCustomerId++;
    }

    int getCustomerId() const { return customerId; }
    const string& getName() const { return name; }

    Account& openAccount(double openingBalance = 0.0) {
        accounts.emplace_back(openingBalance);
        return accounts.back();
    }

    vector<Account>& getAccounts() { return accounts; }

    Account* findAccount(int accountNumber) {
        for (auto &acc : accounts) {
            if (acc.getAccountNumber() == accountNumber) return &acc;
        }
        return nullptr;
    }

    void printSummary() const {
        cout << "Customer #" << customerId << " - " << name << "\n";
        for (const auto &acc : accounts) {
            cout << "  Account #" << acc.getAccountNumber()
                 << " | Balance: " << fixed << setprecision(2) << acc.getBalance() << "\n";
        }
    }
};
int Customer::nextCustomerId = 1;

// ---------------- Bank ----------------
class Bank {
private:
    vector<Customer> customers;

public:
    Customer& addCustomer(const string &name) {
        customers.emplace_back(name);
        return customers.back();
    }

    vector<Customer>& getCustomers() { return customers; }

    Customer* findCustomerById(int id) {
        for (auto &c : customers) {
            if (c.getCustomerId() == id) return &c;
        }
        return nullptr;
    }

    // Search every customer's accounts for the given account number
    pair<Customer*, Account*> findAccountGlobally(int accountNumber) {
        for (auto &c : customers) {
            Account* acc = c.findAccount(accountNumber);
            if (acc) return {&c, acc};
        }
        return {nullptr, nullptr};
    }

    bool transfer(Account &from, Account &to, double amount) {
        if (amount <= 0 || amount > from.getBalance()) return false;
        from.recordTransferOut(amount);
        to.recordTransferIn(amount);
        return true;
    }

    void listAllCustomers() const {
        if (customers.empty()) {
            cout << "No customers registered yet.\n";
            return;
        }
        for (const auto &c : customers) {
            c.printSummary();
        }
    }
};

// ---------------- Input helpers ----------------
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        cout << "Invalid input. Please enter a number.\n";
        clearInputBuffer();
    }
}

double readPositiveDouble(const string &prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0) return value;
        cout << "Invalid input. Please enter a positive number.\n";
        clearInputBuffer();
    }
}

// ---------------- Menu operations ----------------
void createCustomerMenu(Bank &bank) {
    cout << "\nEnter customer name: ";
    cin >> ws;
    string name;
    getline(cin, name);
    Customer &c = bank.addCustomer(name);
    cout << "Customer created with ID #" << c.getCustomerId() << "\n";

    cout << "Open an initial account for this customer? (y/n): ";
    char choice;
    cin >> choice;
    if (tolower(choice) == 'y') {
        double opening = readPositiveDouble("Enter opening deposit amount (0 for none): ");
        Account &acc = c.openAccount(opening);
        cout << "Account #" << acc.getAccountNumber() << " opened with balance "
             << fixed << setprecision(2) << acc.getBalance() << "\n";
    }
}

void openAccountMenu(Bank &bank) {
    int custId = readInt("Enter customer ID: ");
    Customer *c = bank.findCustomerById(custId);
    if (!c) {
        cout << "Customer not found.\n";
        return;
    }
    double opening = readPositiveDouble("Enter opening deposit amount (0 for none): ");
    Account &acc = c->openAccount(opening);
    cout << "Account #" << acc.getAccountNumber() << " opened for " << c->getName()
         << " with balance " << fixed << setprecision(2) << acc.getBalance() << "\n";
}

void depositMenu(Bank &bank) {
    int accNum = readInt("Enter account number: ");
    auto [cust, acc] = bank.findAccountGlobally(accNum);
    if (!acc) {
        cout << "Account not found.\n";
        return;
    }
    double amount = readPositiveDouble("Enter deposit amount: ");
    if (acc->deposit(amount)) {
        cout << "Deposit successful. New balance: " << fixed << setprecision(2) << acc->getBalance() << "\n";
    } else {
        cout << "Deposit failed.\n";
    }
}

void withdrawMenu(Bank &bank) {
    int accNum = readInt("Enter account number: ");
    auto [cust, acc] = bank.findAccountGlobally(accNum);
    if (!acc) {
        cout << "Account not found.\n";
        return;
    }
    double amount = readPositiveDouble("Enter withdrawal amount: ");
    if (acc->withdraw(amount)) {
        cout << "Withdrawal successful. New balance: " << fixed << setprecision(2) << acc->getBalance() << "\n";
    } else {
        cout << "Withdrawal failed: insufficient funds or invalid amount.\n";
    }
}

void transferMenu(Bank &bank) {
    int fromNum = readInt("Enter source account number: ");
    int toNum = readInt("Enter destination account number: ");

    auto [fromCust, fromAcc] = bank.findAccountGlobally(fromNum);
    auto [toCust, toAcc] = bank.findAccountGlobally(toNum);

    if (!fromAcc || !toAcc) {
        cout << "One or both accounts not found.\n";
        return;
    }
    if (fromAcc->getAccountNumber() == toAcc->getAccountNumber()) {
        cout << "Cannot transfer to the same account.\n";
        return;
    }

    double amount = readPositiveDouble("Enter transfer amount: ");
    if (bank.transfer(*fromAcc, *toAcc, amount)) {
        cout << "Transfer successful.\n";
        cout << "  Account #" << fromAcc->getAccountNumber() << " new balance: "
             << fixed << setprecision(2) << fromAcc->getBalance() << "\n";
        cout << "  Account #" << toAcc->getAccountNumber() << " new balance: "
             << fixed << setprecision(2) << toAcc->getBalance() << "\n";
    } else {
        cout << "Transfer failed: insufficient funds or invalid amount.\n";
    }
}

void viewAccountMenu(Bank &bank) {
    int accNum = readInt("Enter account number: ");
    auto [cust, acc] = bank.findAccountGlobally(accNum);
    if (!acc) {
        cout << "Account not found.\n";
        return;
    }
    cout << "\nAccount #" << acc->getAccountNumber() << " (" << cust->getName() << ")\n";
    cout << "Current Balance: " << fixed << setprecision(2) << acc->getBalance() << "\n\n";
    cout << "Recent Transactions:\n";
    acc->printHistory(10);
}

// ---------------- Main ----------------
int main() {
    Bank bank;
    int choice;

    cout << "========================================\n";
    cout << "           BANKING SYSTEM\n";
    cout << "========================================\n";

    do {
        cout << "\nMenu:\n";
        cout << "  1. Create Customer\n";
        cout << "  2. Open Additional Account\n";
        cout << "  3. Deposit\n";
        cout << "  4. Withdraw\n";
        cout << "  5. Transfer Funds\n";
        cout << "  6. View Account Details / Transaction History\n";
        cout << "  7. List All Customers & Accounts\n";
        cout << "  8. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input.\n";
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: createCustomerMenu(bank); break;
            case 2: openAccountMenu(bank); break;
            case 3: depositMenu(bank); break;
            case 4: withdrawMenu(bank); break;
            case 5: transferMenu(bank); break;
            case 6: viewAccountMenu(bank); break;
            case 7: bank.listAllCustomers(); break;
            case 8: cout << "Thank you for using the Banking System. Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }

    } while (choice != 8);

    return 0;
}
