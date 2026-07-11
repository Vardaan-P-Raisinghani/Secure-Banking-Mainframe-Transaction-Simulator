#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

// ==========================================
// UTILITY/INPUT HELPER FUNCTIONS
// ==========================================

// Flushes input stream buffer
void clearBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Extracts validated double input
double getValidDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        clearBuffer();
        cout << "Invalid input. Please enter a valid number.\n";
    }
}

// Extracts validated integer input
int getValidInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        clearBuffer();
        cout << "Invalid input. Please enter a valid integer.\n";
    }
}

// Validates fixed-length numeric string
string getDigitString(const string& prompt, size_t exactLength) {
    string val;
    while (true) {
        cout << prompt;
        cin >> val;
        
        bool isAllDigits = all_of(val.begin(), val.end(), ::isdigit);
        
        if (val.length() == exactLength && isAllDigits) {
            return val;
        }
        cout << "Error: Input must be exactly " << exactLength << " numeric digits. Try again.\n";
    }
}

// ==========================================
// BANKING CORE SYSTEM
// ==========================================

class registrationDesk;

// Secure customer data model
class customerProfile {
private:
    string bankId;          
    string fullName;
    string aadhaarCard;   
    string securePassword;

    customerProfile(string id, string name, string aadhaar, string password) 
        : bankId(id), fullName(name), aadhaarCard(aadhaar), securePassword(password) {}

    bool verifyPassword(string inputPassword) const {
        return (inputPassword == securePassword);
    }

    // Overloaded stream insertion operator
    friend ostream& operator<<(ostream& os, const customerProfile& profile) {
        os << "   -> Bank ID:   " << profile.bankId << "\n"
           << "   -> Full Name: " << profile.fullName << "\n"
           << "   -> Aadhaar:   " << profile.aadhaarCard << "\n";
        return os;
    }

    friend class registrationDesk;
};

// Central registry for KYC records
class registrationDesk {
private:
    registrationDesk() {}
    unordered_map<string, customerProfile*> database;
    int totalCustomersRegistered = 0;

    string generateNextBankId() {
        totalCustomersRegistered++;
        return "CIF" + to_string(1000 + totalCustomersRegistered);
    }

public:
    registrationDesk(const registrationDesk&) = delete;
    void operator=(const registrationDesk&) = delete;

    // Returns registry singleton instance
    static registrationDesk& getMasterRegistry() {
        static registrationDesk instance;
        return instance;
    }

    // Registers unique customer profile
    bool registerNewCustomer(string name, string aadhaar, string password) {
        if (database.find(aadhaar) != database.end()) {
            cout << "ERROR: KYC with this Aadhaar already exists in the system.\n";
            return false;
        }

        string newBankId = generateNextBankId();
        customerProfile* freshCustomer = new customerProfile(newBankId, name, aadhaar, password);
        database.insert({aadhaar, freshCustomer});

        cout << "SUCCESS: KYC registered. Your Bank CIF ID is: " << newBankId << "\n";
        return true;
    }

    // Verifies user profile credentials
    bool authenticateCustomer(string aadhaar, string password) const {
        auto it = database.find(aadhaar);
        if (it == database.end()) return false;
        return it->second->verifyPassword(password);
    }

    // Displays profile via Aadhaar key
    void printCustomerInfo(string aadhaar, string inputPassword) {
        auto it = database.find(aadhaar);
        if (it == database.end()) {
            cout << "ERROR: No records found for this identity!\n";
            return;
        }

        if (it->second->verifyPassword(inputPassword)) {
            cout << "Access Granted\n" << *(it->second);
        } else {
            cout << "SECURITY ALERT: Unauthorized Profile Access Blocked! Wrong Password.\n";
        }
    }

    // Displays profile via CIF ID
    void printCustomerInfoByBankId(string id, string inputPassword) {
        for (const auto& pair : database) {
            if (pair.second->bankId == id) {
                if (pair.second->verifyPassword(inputPassword)) {
                    cout << "Access Granted\n" << *(pair.second);
                } else {
                    cout << "SECURITY ALERT: Unauthorized Profile Access Blocked! Wrong Password.\n";
                }
                return;
            }
        }
        cout << "ERROR: No records found for this Profile Number!\n";
    }

    // Deletes customer from system
    bool deregisterCustomer(string aadhaar, string inputPassword) {
        auto it = database.find(aadhaar);
        if (it == database.end()) {
            cout << "ERROR: Identity profile not found!\n";
            return false;
        }

        if (!it->second->verifyPassword(inputPassword)) {
            cout << "SECURITY ALERT: De-registration denied due to invalid credentials!\n";
            return false;
        }

        delete it->second;
        database.erase(it);
        cout << "SUCCESS: Customer KYC profile has been completely removed.\n";
        return true;
    }

    ~registrationDesk() {
        for (auto p : database) delete p.second; 
        database.clear();
    }
};

class bankLedger; 

// Abstract parent bank account
class bankAccount {
friend class bankLedger;

protected:
    string accountNumber;
    double balance;
    string accountPin;

    bankAccount(string accNum, double initialDeposit, string pin) 
        : accountNumber(accNum), balance(initialDeposit), accountPin(pin) {}

    virtual ~bankAccount() {}

    virtual void deposit(double amount) {
        if (amount <= 0) return;
        balance += amount;
    }

    virtual bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }

    bool verifyPin(string inputPin) const {
        return (inputPin == accountPin);
    }

    virtual void processMonthEnd() = 0;
    virtual void printMonthEndReport() const = 0;
    
    // Abstract contract for asset specs
    virtual void printAccountDetails() const = 0;
    
    virtual bool canClose(double& finalSettlement) {
        finalSettlement = balance;
        return true;
    }
};

// ==========================================
// 100% LOCKED DOWN CHILD CLASSES (NO PUBLIC SECTIONS)
// ==========================================

// Traditional consumer savings model
class savingsAccount : public bankAccount {
private:
    friend class bankLedger; 

    double interestRate = 0.04;
    double minimumBalance = 5000.0;
    double monthlyPenalty = 100.0;

    double lastInterestEarned = 0.0;
    double lastPenaltyApplied = 0.0;
    bool wasBelowMinimum = false;

    savingsAccount(string accNum, double initialDeposit, string pin)
        : bankAccount(accNum, initialDeposit, pin) {}

    void processMonthEnd() override {
        lastInterestEarned = 0.0;
        lastPenaltyApplied = 0.0;

        if (balance < minimumBalance) {
            wasBelowMinimum = true;
            if (balance > 0) {
                lastPenaltyApplied = min(balance, monthlyPenalty);
                balance -= lastPenaltyApplied; 
            }
        } else {
            wasBelowMinimum = false;
            lastInterestEarned = balance * (interestRate / 12.0);
            balance += lastInterestEarned;
        }
    }

    void printMonthEndReport() const override {
        if (wasBelowMinimum) {
            cout << "   Alert: Balance below target of INR " << minimumBalance << "\n"
                      << "   Penalty Deducted: -INR " << lastPenaltyApplied << "\n";
        } else {
            cout << "   Status: Healthy balance!\n"
                      << "   Interest Credited: +INR " << lastInterestEarned << "\n";
        }
        cout << "   Available Balance: INR " << balance << "\n";
    }

    void printAccountDetails() const override {
        cout << "\n--- Savings Account Specifications ---\n"
                  << "   Account Number:           " << accountNumber << "\n"
                  << "   Current Available Ledger: INR " << balance << "\n"
                  << "   Annualized Yield Rate:    " << (interestRate * 100.0) << "%\n"
                  << "   Statutory Limit Baseline: INR " << minimumBalance << "\n"
                  << "   Non-Compliance Penalty:   INR " << monthlyPenalty << "\n";
    }
};

// Commercial checking overdraft model
class currentAccount : public bankAccount {
private:
    friend class bankLedger;

    double minimumBalance = 10000.0;
    double overdraftLimit = 50000.0;
    double monthlyPenalty = 500.0;

    double lastPenaltyApplied = 0.0;
    bool wasBelowMinimum = false;

    currentAccount(string accNum, double initialDeposit, string pin)
        : bankAccount(accNum, initialDeposit, pin) {}

    bool withdraw(double amount) override {
        if (amount <= 0) return false;
        if (balance - amount < -overdraftLimit) return false;
        balance -= amount;
        return true;
    }

    void processMonthEnd() override {
        lastPenaltyApplied = 0.0;

        if (balance < minimumBalance) {
            wasBelowMinimum = true;
            lastPenaltyApplied = monthlyPenalty;
            balance = max(balance - monthlyPenalty, -overdraftLimit);
        } else {
            wasBelowMinimum = false;
        }
    }

    void printMonthEndReport() const override {
        if (wasBelowMinimum) {
            cout << "   Alert: Balance below target of INR " << minimumBalance << "\n"
                      << "   Penalty Deducted: -INR " << lastPenaltyApplied << "\n";
        }
        cout << "   Current Balance: INR " << balance << " (Limit: -" << overdraftLimit << ")\n";
    }

    void printAccountDetails() const override {
        cout << "\n--- Current Business Account Specifications ---\n"
                  << "   Account Number:           " << accountNumber << "\n"
                  << "   Current Available Ledger: INR " << balance << "\n"
                  << "   Maintenance Threshold:    INR " << minimumBalance << "\n"
                  << "   Overdraft Safety Buffer:  INR " << overdraftLimit << "\n"
                  << "   Non-Compliance Penalty:   INR " << monthlyPenalty << "\n";
    }
    
    bool canClose(double& finalSettlement) override {
        if (balance < 0) {
            cout << "CLOSURE DENIED: You must clear your negative dues of INR " << -balance << " first.\n";
            return false;
        }
        finalSettlement = balance;
        return true;
    }
};

// Locked maturity investment model
class fixedDepositAccount : public bankAccount {
private:
    friend class bankLedger;

    double interestRate = 0.07;
    int totalTenureMonths;
    int monthsElapsed = 0;
    double lastInterestEarned = 0.0;
    bool isMatured = false;

    fixedDepositAccount(string accNum, double initialDeposit, string pin, int tenure)
        : bankAccount(accNum, initialDeposit, pin), totalTenureMonths(tenure) {}

    void deposit(double amount) override {
        cout << "TRANSACTION BLOCKED: Fixed Deposits do not accept top-up deposits.\n";
    }

    bool withdraw(double amount) override {
        if (!isMatured) return false;
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }

    void processMonthEnd() override {
        lastInterestEarned = 0.0;
        if (!isMatured) {
            monthsElapsed++;
            lastInterestEarned = balance * (interestRate / 12.0);
            balance += lastInterestEarned;
            if (monthsElapsed >= totalTenureMonths) isMatured = true;
        }
    }

    void printMonthEndReport() const override {
        cout << "   Progress: " << monthsElapsed << " / " << totalTenureMonths << " months\n"
                  << "   Interest Credited: +INR " << lastInterestEarned << "\n"
                  << "   Status: " << (isMatured ? "UNLOCKED" : "LOCKED") << "\n"
                  << "   Total Value: INR " << balance << "\n";
    }

    void printAccountDetails() const override {
        cout << "\n--- Fixed Deposit Certificate Specs ---\n"
                  << "   Account Number:           " << accountNumber << "\n"
                  << "   Principal Value + Growth: INR " << balance << "\n"
                  << "   Locked Maturity Yield:    " << (interestRate * 100.0) << "%\n"
                  << "   Investment Clock Range:   " << monthsElapsed << " / " << totalTenureMonths << " Months\n"
                  << "   Maturity State Status:    " << (isMatured ? "UNLOCKED (Matured)" : "LOCKED (Asset Frozen)") << "\n";
    }
    
    bool canClose(double& finalSettlement) override {
        if (!isMatured) {
            cout << "CLOSURE DENIED: Account is locked until maturity timeline complete.\n";
            return false;
        }
        finalSettlement = balance;
        return true;
    }
};

// Statutory capped inclusion model
class janDhanAccount : public bankAccount {
private:
    friend class bankLedger;

    double interestRate = 0.04;
    double maxBalanceCap = 50000.0; 
    double lastInterestEarned = 0.0;
    bool isCreditFrozen; 

    janDhanAccount(string accNum, double initialDeposit, string pin)
        : bankAccount(accNum, initialDeposit, pin) {
        isCreditFrozen = (initialDeposit >= maxBalanceCap); 
    }

    void deposit(double amount) override {
        if (amount <= 0) return;
        if (isCreditFrozen) {
            cout << "DEPOSIT BLOCKED: Account frozen due to INR 50000 cap boundary!\n";
            return;
        }
        if (balance + amount > maxBalanceCap) {
            cout << "REJECTED: Deposit pushes account balance beyond max Jan Dhan limit!\n";
            return;
        }
        balance += amount;
    }

    bool withdraw(double amount) override {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        if (balance < maxBalanceCap) isCreditFrozen = false;
        return true;
    }

    void processMonthEnd() override {
        lastInterestEarned = balance * (interestRate / 12.0);
        balance += lastInterestEarned;
        if (balance >= maxBalanceCap) isCreditFrozen = true; 
    }

    void printMonthEndReport() const override {
        cout << "   Interest Credited: +INR " << lastInterestEarned << "\n"
                  << "   Total Value: INR " << balance << "\n";
        if (isCreditFrozen) cout << "   ALERT: Incoming credits FROZEN (Cap exceeded).\n";
    }

    void printAccountDetails() const override {
        cout << "\n--- Jan Dhan Inclusive Account Specs ---\n"
                  << "   Account Number:           " << accountNumber << "\n"
                  << "   Current Available Ledger: INR " << balance << "\n"
                  << "   Annualized Interest Rate: " << (interestRate * 100.0) << "%\n"
                  << "   Statutory Maximum Cap:    INR " << maxBalanceCap << "\n"
                  << "   Deposit Freeze Violation: " << (isCreditFrozen ? "FROZEN (Overload)" : "OPERATIONAL") << "\n";
    }
};

// Core ledger account factory
class bankLedger {
private:
    unordered_map<string, bankAccount*> accountDatabase;
    int totalAccountsCreated = 0;
    bankLedger() {}

    string generateNextAccountNumber() {
        totalAccountsCreated++;
        return "VAR" + to_string(1000 + totalAccountsCreated);
    }

public:
    bankLedger(const bankLedger&) = delete;
    void operator=(const bankLedger&) = delete;

    // Returns ledger singleton instance
    static bankLedger& getMasterLedger() {
        static bankLedger ledgerInstance;
        return ledgerInstance;
    }

    string openSavingsAccount(double initialDeposit, string pin) {
        if (initialDeposit < 5000.0 || initialDeposit < 0) return "";
        string accNum = generateNextAccountNumber();
        accountDatabase[accNum] = new savingsAccount(accNum, initialDeposit, pin);
        return accNum;
    }

    string openCurrentAccount(double initialDeposit, string pin) {
        if (initialDeposit < 10000.0 || initialDeposit < 0) return "";
        string accNum = generateNextAccountNumber();
        accountDatabase[accNum] = new currentAccount(accNum, initialDeposit, pin);
        return accNum;
    }

    string openFixedDepositAccount(double initialDeposit, string pin, int tenure) {
        if (initialDeposit < 10000.0 || initialDeposit < 0) return "";
        string accNum = generateNextAccountNumber();
        accountDatabase[accNum] = new fixedDepositAccount(accNum, initialDeposit, pin, tenure);
        return accNum;
    }

    string openJanDhanAccount(double initialDeposit, string pin) {
        if (initialDeposit > 50000.0 || initialDeposit < 0) return "";
        string accNum = generateNextAccountNumber();
        accountDatabase[accNum] = new janDhanAccount(accNum, initialDeposit, pin);
        return accNum;
    }

    // Validates and closes accounts
    bool closeAccount(string accNum, string inputPin) {
        auto it = accountDatabase.find(accNum);
        if (it == accountDatabase.end()) {
            cout << "ERROR: Account " << accNum << " not found!\n";
            return false;
        }
        if (!it->second->verifyPin(inputPin)) {
            cout << "SECURITY ALERT: Unauthorized Account Closure Blocked! Invalid PIN.\n";
            return false;
        }
        
        double finalSettlement = 0.0;
        if (!it->second->canClose(finalSettlement)) {
            return false; 
        }
        
        cout << "SUCCESS: Account deleted. Final Settlement of INR " << finalSettlement << " handed to customer.\n";
        delete it->second;
        accountDatabase.erase(it);
        return true;
    }

    // Processes open credit routing
    void makeDeposit(string accNum, double amount) {
        auto it = accountDatabase.find(accNum);
        if (it == accountDatabase.end()) {
            cout << "ERROR: Target account routing destination not found.\n";
            return;
        }
        if (amount <= 0) {
            cout << "ERROR: Deposit amount must be a positive (+ve) value!\n";
            return;
        }
        
        double prevBalance = it->second->balance;
        it->second->deposit(amount); 
        
        if (it->second->balance > prevBalance) {
            cout << "SUCCESS: Deposit routing processed successfully.\n";
        }
    }

    // Validates and processes withdrawals
    void makeWithdrawal(string accNum, double amount, string inputPin) {
        auto it = accountDatabase.find(accNum);
        if (it != accountDatabase.end()) {
            if (it->second->verifyPin(inputPin)) {
                if (it->second->withdraw(amount)) {
                    cout << "SUCCESS: Vault signature match. Please collect cash.\n";
                } else {
                    cout << "FAILED: Insufficient liquidity limits or asset is locked.\n";
                }
            } else {
                cout << "SECURITY ALERT: Unauthorized Cash Extraction Blocked! Wrong PIN.\n";
            }
        } else {
            cout << "ERROR: Account pointer target context missing.\n";
        }
    }

    // Executes monthly batch processing
    void runAllMonthEndCalculations() {
        for (const auto& pair : accountDatabase) {
            pair.second->processMonthEnd();
        }
    }

    // Prints monthly simulation logs
    void printMonthlyStatement(string accNum, string inputPin) const {
        auto it = accountDatabase.find(accNum);
        if (it != accountDatabase.end()) {
            if (it->second->verifyPin(inputPin)) {
                it->second->printMonthEndReport();
            } else {
                cout << "SECURITY ALERT: Unauthorized Statement Read Blocked! Wrong PIN.\n";
            }
        } else {
            cout << "ERROR: Account matching this token context not found.\n";
        }
    }

    // Displays detailed asset specs
    void printAccountDetails(string accNum, string inputPin) const {
        auto it = accountDatabase.find(accNum);
        if (it != accountDatabase.end()) {
            if (it->second->verifyPin(inputPin)) {
                it->second->printAccountDetails();
            } else {
                cout << "SECURITY ALERT: Unauthorized Account Access Blocked! Wrong PIN.\n";
            }
        } else {
            cout << "ERROR: Account matching this token context not found.\n";
        }
    }

    ~bankLedger() {
        for (auto pair : accountDatabase) delete pair.second;
        accountDatabase.clear();
    }
};

// System entry orchestrator loop
int main() {
    cout << fixed << setprecision(2); 
    
    registrationDesk& registry = registrationDesk::getMasterRegistry();
    bankLedger& ledger = bankLedger::getMasterLedger();

    unordered_map<string, vector<string>> customerAccounts;
    unordered_set<string> activeRegistrations;

    cout << "\n=========================================\n"
         << "       WELCOME TO VARDAAN'S BANK\n"
         << "=========================================\n"
         << "1) Register (Create New KYC)\n"
         << "2) Fetch Profile Info (via Aadhaar)\n"
         << "3) Fetch Profile Info (via Profile Number/CIF ID)\n"
         << "4) De-register Profile\n"
         << "5) Create New Account\n"
         << "6) View Account Details (Specs & Balance)\n"
         << "7) Deposit Money\n"
         << "8) Withdraw Money\n"
         << "9) Simulate Month End Cycle\n"
         << "10) View Month End Simulation Changes\n"
         << "11) Delete Account\n"
         << "12) Exit Terminal\n"
         << "=========================================\n";

    while (true) {
        
        cout << "\n\n\n";
        int userChoice = getValidInt("Choose an option (1-12): ");

        if (userChoice == 12) {
            cout << "Shutting down system mainframes. Thank you!\n";
            break;
        }

        switch (userChoice) {
            case 1: {
                string customerName, aadhaarCard, securePassword;
                cout << "\n--- New KYC Registration ---\nEnter Full Name: ";
                clearBuffer();
                getline(cin, customerName);
                
                aadhaarCard = getDigitString("Enter 12-Digit Aadhaar Card Number: ", 12);
                cout << "Create Secure Profile Password: ";
                cin >> securePassword;

                if (registry.registerNewCustomer(customerName, aadhaarCard, securePassword)) {
                    activeRegistrations.insert(aadhaarCard); 
                }
                break;
            }
            case 2: {
                string aadhaarCard = getDigitString("\n--- Profile Fetch (via Aadhaar) ---\nEnter 12-Digit Aadhaar: ", 12);
                cout << "Enter Profile Password: ";
                string securePassword;
                cin >> securePassword;
                registry.printCustomerInfo(aadhaarCard, securePassword);
                break;
            }
            case 3: { 
                cout << "\n--- Profile Fetch (via Profile Number) ---\n";
                string cifId;
                cout << "Enter Customer Profile Number (CIF ID): ";
                cin >> cifId;
                cout << "Enter Profile Password: ";
                string securePassword;
                cin >> securePassword;
                registry.printCustomerInfoByBankId(cifId, securePassword);
                break;
            }
            case 4: {
                string aadhaarCard = getDigitString("\n--- De-registration ---\nEnter 12-Digit Aadhaar: ", 12);

                if (customerAccounts.find(aadhaarCard) != customerAccounts.end() && !customerAccounts[aadhaarCard].empty()) {
                    cout << "COMPLIANCE ERROR: Active open accounts exist. Close all asset links first via Option 11.\n";
                    break;
                }

                cout << "Enter Password to verify removal challenge: ";
                string securePassword;
                cin >> securePassword;

                if (registry.deregisterCustomer(aadhaarCard, securePassword)) {
                    activeRegistrations.erase(aadhaarCard);
                    customerAccounts.erase(aadhaarCard);
                }
                break;
            }
            case 5: {
                string aadhaarCard = getDigitString("\n--- New Account Provisioning ---\nEnter 12-Digit Aadhaar: ", 12);

                if (activeRegistrations.find(aadhaarCard) == activeRegistrations.end()) {
                    cout << "ACCESS DENIED: No active KYC registration found matching this profile token.\n";
                    break;
                }

                cout << "Enter Profile Password to authorize account generation: ";
                string profilePassword;
                cin >> profilePassword;
                if (!registry.authenticateCustomer(aadhaarCard, profilePassword)) {
                    cout << "SECURITY ALERT: Authorization Failure! Account provision signature rejected.\n";
                    break;
                }

                cout << "\n1. Savings Account (Min INR 5000)\n"
                     << "2. Create Current Account (Min INR 10000)\n"
                     << "3. Fixed Deposit Account (Min INR 10000)\n"
                     << "4. Jan Dhan Account (Max INR 50000)\n";
                
                int accountTypeChoice = getValidInt("Select category (1-4): ");
                double initialDeposit = getValidDouble("Enter Opening Deposit: INR ");
                string accountPin = getDigitString("Create 4-Digit Secure PIN: ", 4);
                string generatedAccNum = "";

                if (accountTypeChoice == 1) {
                    generatedAccNum = ledger.openSavingsAccount(initialDeposit, accountPin);
                } else if (accountTypeChoice == 2) {
                    generatedAccNum = ledger.openCurrentAccount(initialDeposit, accountPin);
                } else if (accountTypeChoice == 3) {
                    int tenureMonths = 0;
                    while (tenureMonths <= 0) tenureMonths = getValidInt("Enter Tenure (Months > 0): ");
                    generatedAccNum = ledger.openFixedDepositAccount(initialDeposit, accountPin, tenureMonths);
                } else if (accountTypeChoice == 4) {
                    generatedAccNum = ledger.openJanDhanAccount(initialDeposit, accountPin);
                } else {
                    cout << "Invalid classification category input!\n";
                    break;
                }

                if (generatedAccNum != "") {
                    customerAccounts[aadhaarCard].push_back(generatedAccNum);
                    cout << "SUCCESS: Account Number assigned -> " << generatedAccNum << "\n";
                } else {
                    cout << "ERROR: Creation failed due to deposit threshold constraints!\n";
                }
                break;
            }
            case 6: { 
                cout << "\n--- View Account Details Deck ---\n";
                string accountNumber;
                cout << "Enter Target Account Number: ";
                cin >> accountNumber;
                string accountPin = getDigitString("Enter 4-Digit Secure PIN: ", 4);
                ledger.printAccountDetails(accountNumber, accountPin);
                break;
            }
            case 7: {
                cout << "\n--- Deposit Desk ---\n";
                string accountNumber;
                cout << "Enter Target Account Number: ";
                cin >> accountNumber;
                double depositAmount = getValidDouble("Enter Deposit Value: INR ");
                ledger.makeDeposit(accountNumber, depositAmount);
                break;
            }
            case 8: {
                cout << "\n--- Withdrawal Desk ---\n";
                string accountNumber;
                cout << "Enter Source Account Number: ";
                cin >> accountNumber;
                double withdrawalAmount = getValidDouble("Enter Withdrawal Value: INR ");
                string accountPin = getDigitString("Enter 4-Digit Secure PIN: ", 4);
                ledger.makeWithdrawal(accountNumber, withdrawalAmount, accountPin);
                break;
            }
            case 9: { 
                cout << "\nDo you want to simulate month end? (yes/no): ";
                string simulationChoice;
                cin >> simulationChoice;

                if (simulationChoice == "yes" || simulationChoice == "YES") {
                    ledger.runAllMonthEndCalculations();
                    cout << "Automated background calculations processing complete.\n";
                } else {
                    cout << "Simulation execution sequence aborted.\n";
                }
                break;
            }
            case 10: { 
                cout << "\n--- Month End Simulation Viewer Terminal ---\n";
                string targetAcc;
                cout << "Enter Target Account Number: ";
                cin >> targetAcc;
                string checkPin = getDigitString("Enter 4-Digit Secure PIN: ", 4);
                ledger.printMonthlyStatement(targetAcc, checkPin);
                break;
            }
            case 11: {
                cout << "\n--- Account Closure Vault ---\n";
                string accountNumber;
                cout << "Enter Account Number to Delete: ";
                cin >> accountNumber;
                string accountPin = getDigitString("Enter 4-Digit Secure PIN: ", 4);

                if (ledger.closeAccount(accountNumber, accountPin)) {
                    for (auto& pair : customerAccounts) {
                        auto& accountVector = pair.second;
                        auto position = find(accountVector.begin(), accountVector.end(), accountNumber);
                        if (position != accountVector.end()) {
                            accountVector.erase(position);
                            break;
                        }
                    }
                }
                break;
            }
            default:
                cout << "Selection parameter out of range. Pick 1 to 12.\n";
        }
    }
    return 0;
}