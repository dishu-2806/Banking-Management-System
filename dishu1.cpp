#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
#include <limits>

using namespace std;

// Transaction class to store transaction history
class Transaction {
private:
    string type;
    double amount;
    string date;
    double balance;

public:
    Transaction(string t, double amt, string d, double bal) 
        : type(t), amount(amt), date(d), balance(bal) {}
    
    void display() const {
        cout << left << setw(15) << type 
             << setw(12) << fixed << setprecision(2) << amount 
             << setw(20) << date 
             << setw(12) << balance << endl;
    }
};

// Base Account class
class Account {
protected:
    int accountNumber;
    string accountHolderName;
    double balance;
    vector<Transaction> transactions;
    
    string getCurrentDateTime() {
        time_t now = time(0);
        char* dt = ctime(&now);
        string dateTime(dt);
        dateTime.pop_back(); // Remove newline
        return dateTime;
    }

public:
    Account(int accNum, string name, double initialBalance) 
        : accountNumber(accNum), accountHolderName(name), balance(initialBalance) {
        transactions.push_back(Transaction("Opening", initialBalance, getCurrentDateTime(), balance));
    }
    
    virtual ~Account() {}
    
    int getAccountNumber() const { return accountNumber; }
    string getName() const { return accountHolderName; }
    double getBalance() const { return balance; }
    
    virtual void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            transactions.push_back(Transaction("Deposit", amount, getCurrentDateTime(), balance));
            cout << "\n✓ Deposit successful! New balance: Rs. " << fixed << setprecision(2) << balance << endl;
        } else {
            cout << "\n✗ Invalid amount!" << endl;
        }
    }
    
    virtual bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "\n✗ Invalid amount!" << endl;
            return false;
        }
        if (amount > balance) {
            cout << "\n✗ Insufficient balance!" << endl;
            return false;
        }
        balance -= amount;
        transactions.push_back(Transaction("Withdrawal", amount, getCurrentDateTime(), balance));
        cout << "\n✓ Withdrawal successful! New balance: Rs. " << fixed << setprecision(2) << balance << endl;
        return true;
    }
    
    virtual void displayInfo() const {
        cout << "\n" << string(60, '=') << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolderName << endl;
        cout << "Current Balance: Rs. " << fixed << setprecision(2) << balance << endl;
    }
    
    void displayTransactionHistory() const {
        cout << "\n" << string(70, '=') << endl;
        cout << "Transaction History for Account: " << accountNumber << endl;
        cout << string(70, '=') << endl;
        cout << left << setw(15) << "Type" 
             << setw(12) << "Amount" 
             << setw(20) << "Date & Time" 
             << setw(12) << "Balance" << endl;
        cout << string(70, '-') << endl;
        
        for (const auto& trans : transactions) {
            trans.display();
        }
        cout << string(70, '=') << endl;
    }
};

// Savings Account with interest
class SavingsAccount : public Account {
private:
    double interestRate;

public:
    SavingsAccount(int accNum, string name, double initialBalance, double rate = 4.0) 
        : Account(accNum, name, initialBalance), interestRate(rate) {}
    
    void addInterest() {
        double interest = balance * (interestRate / 100);
        balance += interest;
        transactions.push_back(Transaction("Interest", interest, getCurrentDateTime(), balance));
        cout << "\n✓ Interest added: Rs. " << fixed << setprecision(2) << interest << endl;
        cout << "New balance: Rs. " << balance << endl;
    }
    
    void displayInfo() const override {
        Account::displayInfo();
        cout << "Account Type: Savings" << endl;
        cout << "Interest Rate: " << interestRate << "%" << endl;
        cout << string(60, '=') << endl;
    }
};

// Current Account with overdraft facility
class CurrentAccount : public Account {
private:
    double overdraftLimit;

public:
    CurrentAccount(int accNum, string name, double initialBalance, double odLimit = 5000.0) 
        : Account(accNum, name, initialBalance), overdraftLimit(odLimit) {}
    
    bool withdraw(double amount) override {
        if (amount <= 0) {
            cout << "\n✗ Invalid amount!" << endl;
            return false;
        }
        if (amount > balance + overdraftLimit) {
            cout << "\n✗ Exceeds overdraft limit!" << endl;
            return false;
        }
        balance -= amount;
        transactions.push_back(Transaction("Withdrawal", amount, getCurrentDateTime(), balance));
        cout << "\n✓ Withdrawal successful! New balance: Rs. " << fixed << setprecision(2) << balance << endl;
        return true;
    }
    
    void displayInfo() const override {
        Account::displayInfo();
        cout << "Account Type: Current" << endl;
        cout << "Overdraft Limit: Rs. " << fixed << setprecision(2) << overdraftLimit << endl;
        cout << string(60, '=') << endl;
    }
};

// Bank class to manage multiple accounts
class Bank {
private:
    vector<Account*> accounts;
    int nextAccountNumber;

public:
    Bank() : nextAccountNumber(1001) {}
    
    ~Bank() {
        for (auto acc : accounts) {
            delete acc;
        }
    }
    
    void createSavingsAccount() {
        string name;
        double initialBalance;
        
        cout << "\n--- Create Savings Account ---" << endl;
        cout << "Enter account holder name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter initial deposit (min Rs. 500): ";
        cin >> initialBalance;
        
        if (initialBalance < 500) {
            cout << "\n✗ Minimum deposit is Rs. 500!" << endl;
            return;
        }
        
        accounts.push_back(new SavingsAccount(nextAccountNumber, name, initialBalance));
        cout << "\n✓ Account created successfully!" << endl;
        cout << "Your Account Number: " << nextAccountNumber << endl;
        nextAccountNumber++;
    }
    
    void createCurrentAccount() {
        string name;
        double initialBalance;
        
        cout << "\n--- Create Current Account ---" << endl;
        cout << "Enter account holder name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter initial deposit (min Rs. 1000): ";
        cin >> initialBalance;
        
        if (initialBalance < 1000) {
            cout << "\n✗ Minimum deposit is Rs. 1000!" << endl;
            return;
        }
        
        accounts.push_back(new CurrentAccount(nextAccountNumber, name, initialBalance));
        cout << "\n✓ Account created successfully!" << endl;
        cout << "Your Account Number: " << nextAccountNumber << endl;
        nextAccountNumber++;
    }
    
    Account* findAccount(int accNum) {
        for (auto acc : accounts) {
            if (acc->getAccountNumber() == accNum) {
                return acc;
            }
        }
        return nullptr;
    }
    
    void depositMoney() {
        int accNum;
        double amount;
        
        cout << "\nEnter account number: ";
        cin >> accNum;
        
        Account* acc = findAccount(accNum);
        if (acc) {
            cout << "Enter amount to deposit: Rs. ";
            cin >> amount;
            acc->deposit(amount);
        } else {
            cout << "\n✗ Account not found!" << endl;
        }
    }
    
    void withdrawMoney() {
        int accNum;
        double amount;
        
        cout << "\nEnter account number: ";
        cin >> accNum;
        
        Account* acc = findAccount(accNum);
        if (acc) {
            cout << "Enter amount to withdraw: Rs. ";
            cin >> amount;
            acc->withdraw(amount);
        } else {
            cout << "\n✗ Account not found!" << endl;
        }
    }
    
    void checkBalance() {
        int accNum;
        
        cout << "\nEnter account number: ";
        cin >> accNum;
        
        Account* acc = findAccount(accNum);
        if (acc) {
            acc->displayInfo();
        } else {
            cout << "\n✗ Account not found!" << endl;
        }
    }
    
    void viewTransactionHistory() {
        int accNum;
        
        cout << "\nEnter account number: ";
        cin >> accNum;
        
        Account* acc = findAccount(accNum);
        if (acc) {
            acc->displayTransactionHistory();
        } else {
            cout << "\n✗ Account not found!" << endl;
        }
    }
    
    void listAllAccounts() {
        if (accounts.empty()) {
            cout << "\nNo accounts found!" << endl;
            return;
        }
        
        cout << "\n" << string(80, '=') << endl;
        cout << "All Accounts" << endl;
        cout << string(80, '=') << endl;
        cout << left << setw(15) << "Acc Number" 
             << setw(30) << "Holder Name" 
             << setw(15) << "Balance" << endl;
        cout << string(80, '-') << endl;
        
        for (const auto& acc : accounts) {
            cout << left << setw(15) << acc->getAccountNumber()
                 << setw(30) << acc->getName()
                 << "Rs. " << fixed << setprecision(2) << acc->getBalance() << endl;
        }
        cout << string(80, '=') << endl;
    }
};

int main() {
    Bank bank;
    int choice;
    
    cout << "\n";
    cout << "╔════════════════════════════════════════╗" << endl;
    cout << "║   BANKING MANAGEMENT SYSTEM            ║" << endl;
    cout << "╚════════════════════════════════════════╝" << endl;
    
    do {
        cout << "\n========== MAIN MENU ==========" << endl;
        cout << "1. Create Savings Account" << endl;
        cout << "2. Create Current Account" << endl;
        cout << "3. Deposit Money" << endl;
        cout << "4. Withdraw Money" << endl;
        cout << "5. Check Balance" << endl;
        cout << "6. View Transaction History" << endl;
        cout << "7. List All Accounts" << endl;
        cout << "0. Exit" << endl;
        cout << "===============================" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n✗ Invalid input! Please enter a number." << endl;
            continue;
        }
        
        switch (choice) {
            case 1:
                bank.createSavingsAccount();
                break;
            case 2:
                bank.createCurrentAccount();
                break;
            case 3:
                bank.depositMoney();
                break;
            case 4:
                bank.withdrawMoney();
                break;
            case 5:
                bank.checkBalance();
                break;
            case 6:
                bank.viewTransactionHistory();
                break;
            case 7:
                bank.listAllAccounts();
                break;
            case 0:
                cout << "\n✓ Thank you for using Banking Management System!" << endl;
                break;
            default:
                cout << "\n✗ Invalid choice! Please try again." << endl;
        }
    } while (choice != 0);
    
    return 0;
}