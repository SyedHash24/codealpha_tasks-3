#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <limits>

using namespace std;

// Quick helper to grab the current timestamp for transactions
string getTimestamp() {
    time_t now = time(0);
    char buffer[80];
    struct tm tstruct;
    #if defined(_MSC_VER)
        localtime_s(&tstruct, &now);
    #else
        tstruct = *localtime(&now);
    #endif
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", &tstruct);
    return string(buffer);
}

class Transaction {
private:
    string type;
    double amount;
    double balanceAfter;
    string timeStr;

public:
    Transaction(string t, double amt, double bal) {
        type = t;
        amount = amt;
        balanceAfter = bal;
        timeStr = getTimestamp();
    }

    void printDetails() const {
        cout << left << setw(18) << timeStr 
             << setw(22) << type 
             << "$" << setw(11) << fixed << setprecision(2) << amount 
             << "$" << setw(10) << balanceAfter << endl;
    }
};

class Account {
private:
    int accountNumber;
    double balance;
    vector<Transaction> history;

public:
    Account(int accNum, double initialDeposit) {
        accountNumber = accNum;
        balance = initialDeposit;
        history.push_back(Transaction("Account Opened", initialDeposit, balance));
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    double getBalance() const {
        return balance;
    }

    void deposit(double amount) {
        if (amount <= 0) {
            cout << "\n[!] Please enter an amount greater than zero.\n";
            return;
        }
        balance += amount;
        history.push_back(Transaction("Cash Deposit", amount, balance));
        cout << "\n[+] Successfully deposited $" << fixed << setprecision(2) << amount << ".\n";
    }

    bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "\n[!] Please enter an amount greater than zero.\n";
            return false;
        }
        if (amount > balance) {
            cout << "\n[!] Insufficient balance! Current balance is $" << fixed << setprecision(2) << balance << ".\n";
            return false;
        }
        balance -= amount;
        history.push_back(Transaction("Cash Withdrawal", amount, balance));
        cout << "\n[-] Successfully withdrew $" << fixed << setprecision(2) << amount << ".\n";
        return true;
    }

    void logIncomingTransfer(double amount, int fromAcc) {
        balance += amount;
        history.push_back(Transaction("Transfer In (from #" + to_string(fromAcc) + ")", amount, balance));
    }

    void logOutgoingTransfer(double amount, int toAcc) {
        balance -= amount;
        history.push_back(Transaction("Transfer Out (to #" + to_string(toAcc) + ")", amount, balance));
    }

    void showStatement() const {
        cout << "\n=================================================================\n";
        cout << "                  STATEMENT FOR ACCOUNT #" << accountNumber << "\n";
        cout << "=================================================================\n";
        cout << left << setw(18) << "Date/Time" 
             << setw(22) << "Description" 
             << setw(12) << "Amount" 
             << setw(10) << "Balance" << endl;
        cout << "-----------------------------------------------------------------\n";
        for (const auto& t : history) {
            t.printDetails();
        }
        cout << "=================================================================\n";
    }
};

class Customer {
private:
    int customerId;
    string name;
    vector<Account> accounts;

public:
    Customer(int id, string custName) {
        customerId = id;
        name = custName;
    }

    int getId() const {
        return customerId;
    }

    string getName() const {
        return name;
    }

    void addNewAccount(int accNum, double initialDeposit) {
        accounts.push_back(Account(accNum, initialDeposit));
        cout << "\n[+] New account #" << accNum << " created successfully for " << name << "!\n";
    }

    Account* findAccount(int accNum) {
        for (auto& acc : accounts) {
            if (acc.getAccountNumber() == accNum) {
                return &acc;
            }
        }
        return nullptr;
    }

    void showProfile() const {
        cout << "\n----------------------------------------\n";
        cout << "Customer ID : " << customerId << "\n";
        cout << "Name        : " << name << "\n";
        cout << "Accounts Owned:\n";
        if (accounts.empty()) {
            cout << "  (No accounts registered yet)\n";
        } else {
            for (const auto& acc : accounts) {
                cout << "  - Account #" << acc.getAccountNumber() 
                     << " | Balance: $" << fixed << setprecision(2) << acc.getBalance() << "\n";
            }
        }
        cout << "----------------------------------------\n";
    }
};

// Helper function to handle money transfers between any two accounts across customers
void handleTransfer(vector<Customer>& customers) {
    int fromAccNum, toAccNum;
    double amount;

    cout << "\nEnter your source account number: ";
    cin >> fromAccNum;
    cout << "Enter target destination account number: ";
    cin >> toAccNum;
    cout << "Enter amount to transfer: $";
    cin >> amount;

    if (fromAccNum == toAccNum) {
        cout << "\n[!] You cannot transfer money to the same account.\n";
        return;
    }

    Account* sourceAcc = nullptr;
    Account* targetAcc = nullptr;

    // Search through all customers to locate both accounts
    for (auto& cust : customers) {
        if (!sourceAcc) sourceAcc = cust.findAccount(fromAccNum);
        if (!targetAcc) targetAcc = cust.findAccount(toAccNum);
    }

    if (!sourceAcc) {
        cout << "\n[!] Source account #" << fromAccNum << " could not be found.\n";
        return;
    }
    if (!targetAcc) {
        cout << "\n[!] Target account #" << toAccNum << " could not be found.\n";
        return;
    }
    if (amount <= 0) {
        cout << "\n[!] Transfer amount must be greater than zero.\n";
        return;
    }
    if (sourceAcc->getBalance() < amount) {
        cout << "\n[!] Transfer failed due to insufficient funds in source account.\n";
        return;
    }

    // Execute transfer updates
    sourceAcc->logOutgoingTransfer(amount, toAccNum);
    targetAcc->logIncomingTransfer(amount, fromAccNum);
    
    cout << "\n[+] Successfully transferred $" << fixed << setprecision(2) << amount 
         << " from Account #" << fromAccNum << " to Account #" << toAccNum << "!\n";
}

int main() {
    // Pre-load a few default customers with Muslim names and ready-to-use accounts
    vector<Customer> bankCustomers;
    
    bankCustomers.push_back(Customer(1, "Ahmad Raza"));
    bankCustomers.push_back(Customer(2, "Fatima Noor"));
    bankCustomers.push_back(Customer(3, "Usman Tariq"));

    // Giving each default customer a starting account
    bankCustomers[0].addNewAccount(1001, 1500.00);
    bankCustomers[1].addNewAccount(1002, 2400.50);
    bankCustomers[2].addNewAccount(1003, 800.00);

    int choice = 0;
    while (true) {
        cout << "\n===============================\n";
        cout << "     AL-BARAKA BANK PORTAL     \n";
        cout << "===============================\n";
        cout << "1. View Customer Profiles\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Transfer Funds\n";
        cout << "5. View Account Statement & History\n";
        cout << "6. Exit Program\n";
        cout << "Enter your choice (1-6): ";
        
        if (!(cin >> choice)) {
            cout << "\n[!] Invalid input format. Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 6) {
            cout << "\nThank you for banking with us. Have a great day!\n";
            break;
        }

        switch (choice) {
            case 1: {
                cout << "\n--- Registered Customers ---";
                for (const auto& cust : bankCustomers) {
                    cust.showProfile();
                }
                break;
            }
            case 2: {
                int accNum;
                double amt;
                cout << "\nEnter account number to deposit into: ";
                cin >> accNum;
                cout << "Enter amount to deposit: $";
                cin >> amt;

                bool found = false;
                for (auto& cust : bankCustomers) {
                    Account* acc = cust.findAccount(accNum);
                    if (acc) {
                        acc->deposit(amt);
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "\n[!] Account number #" << accNum << " not found.\n";
                break;
            }
            case 3: {
                int accNum;
                double amt;
                cout << "\nEnter account number to withdraw from: ";
                cin >> accNum;
                cout << "Enter amount to withdraw: $";
                cin >> amt;

                bool found = false;
                for (auto& cust : bankCustomers) {
                    Account* acc = cust.findAccount(accNum);
                    if (acc) {
                        acc->withdraw(amt);
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "\n[!] Account number #" << accNum << " not found.\n";
                break;
            }
            case 4: {
                handleTransfer(bankCustomers);
                break;
            }
            case 5: {
                int accNum;
                cout << "\nEnter account number to view statement: ";
                cin >> accNum;

                bool found = false;
                for (auto& cust : bankCustomers) {
                    Account* acc = cust.findAccount(accNum);
                    if (acc) {
                        acc->showStatement();
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "\n[!] Account number #" << accNum << " not found.\n";
                break;
            }
            default:
                cout << "\n[!] Invalid choice. Please choose a valid option between 1 and 6.\n";
        }
    }

    return 0;
}