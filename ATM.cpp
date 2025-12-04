#include "ATM.h"
#include <cstdlib>

ATM::ATM() {
    balance = 0;
    dailyWithdrawLimit = 0;
    isTransactionMade = false;
}

void ATM::mainMenu() {
    int choice;
    
    while(true) {
        system("cls");
        cout << "==========================================" << endl;
        cout << "           ATM SIMULATION SYSTEM          " << endl;
        cout << "==========================================" << endl;
        cout << "1. Create New Account" << endl;
        cout << "2. Login to Account" << endl;
        cout << "3. Exit" << endl;
        cout << "==========================================" << endl;
        cout << "Enter your choice: ";
        
        if(!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a number." << endl;
            system("pause");
            continue;
        }
        cin.ignore();
        
        switch(choice) {
            case 1:
                createAccount();
                break;
            case 2:
                login();
                break;
            case 3:
                cout << "Thank you for using our ATM system. Goodbye!" << endl;
                return;
            default:
                cout << "Invalid choice! Please try again." << endl;
                system("pause");
        }
    }
}

void ATM::createAccount() {
    system("cls");
    cout << "==========================================" << endl;
    cout << "         CREATE NEW ACCOUNT" << endl;
    cout << "==========================================" << endl;
    
    cout << "Enter Full Name: ";
    getline(cin, fullname);
    
    cout << "Enter Age: ";
    getline(cin, age);
    
    cout << "Enter Gender: ";
    getline(cin, gender);
    
    cout << "Enter Date of Birth (DD/MM/YYYY): ";
    getline(cin, dateofbirth);
    
    cout << "Enter Nationality: ";
    getline(cin, nationality);
    
    cout << "Enter Phone Number: ";
    getline(cin, ph);
    
    cout << "Create Account Number: ";
    getline(cin, acc);
    
    cout << "Create 4-digit PIN: ";
    getline(cin, pin);
    
    // Validate PIN length
    if(pin.length() != 4) {
        cout << "PIN must be 4 digits!" << endl;
        system("pause");
        return;
    }
    
    // Save to file
    ofstream outfile("AtmUserRecord.txt", ios::app);
    if(!outfile) {
        cout << "Error: Cannot open file for writing!" << endl;
        system("pause");
        return;
    }
    
    outfile << fullname << "|" << age << "|" << gender << "|" 
            << dateofbirth << "|" << nationality << "|" << ph << "|" 
            << acc << "|" << pin << "|" << endl;
    outfile.close();
    
    // Initialize balance for new account
    ofstream balanceFile("balance_" + acc + ".txt");
    if(balanceFile) {
        balanceFile << "0" << endl;
        balanceFile.close();
    }
    
    cout << "\nAccount created successfully!" << endl;
    cout << "Your Account Number: " << acc << endl;
    cout << "Initial Balance: NPR 0" << endl;
    system("pause");
}

bool ATM::verifyLogin(string accNum, string pinNum) {
    ifstream infile("AtmUserRecord.txt");
    if(!infile) {
        return false;
    }
    
    string line;
    while(getline(infile, line)) {
        stringstream ss(line);
        string storedName, storedAge, storedGender, storedDOB, storedNationality;
        string storedPhone, storedAcc, storedPin;
        
        getline(ss, storedName, '|');
        getline(ss, storedAge, '|');
        getline(ss, storedGender, '|');
        getline(ss, storedDOB, '|');
        getline(ss, storedNationality, '|');
        getline(ss, storedPhone, '|');
        getline(ss, storedAcc, '|');
        getline(ss, storedPin, '|');
        
        if(storedAcc == accNum && storedPin == pinNum) {
            // Store logged in user info
            fullname = storedName;
            age = storedAge;
            gender = storedGender;
            dateofbirth = storedDOB;
            nationality = storedNationality;
            ph = storedPhone;
            loggedAcc = storedAcc;
            loggedPin = storedPin;
            infile.close();
            return true;
        }
    }
    
    infile.close();
    return false;
}

void ATM::login() {
    system("cls");
    cout << "==========================================" << endl;
    cout << "               LOGIN" << endl;
    cout << "==========================================" << endl;
    
    string accNum, pinNum;
    
    cout << "Enter Account Number: ";
    getline(cin, accNum);
    
    cout << "Enter PIN: ";
    getline(cin, pinNum);
    
    if(verifyLogin(accNum, pinNum)) {
        cout << "\nLogin successful! Welcome " << fullname << "!" << endl;
        system("pause");
        userMenu();
    } else {
        cout << "\nLogin failed! Invalid account number or PIN." << endl;
        system("pause");
    }
}

int ATM::getCurrentBalance() {
    ifstream balanceFile("balance_" + loggedAcc + ".txt");
    if(balanceFile) {
        balanceFile >> balance;
        balanceFile.close();
    } else {
        balance = 0;
    }
    return balance;
}

void ATM::updateBalance(int newBalance) {
    ofstream balanceFile("balance_" + loggedAcc + ".txt");
    if(balanceFile) {
        balanceFile << newBalance << endl;
        balanceFile.close();
    }
    balance = newBalance;
}

void ATM::addTransaction(string transaction) {
    // Get current time
    time_t now = time(0);
    tm* localTime = localtime(&now);
    char timeStr[80];
    strftime(timeStr, sizeof(timeStr), "%d-%m-%Y %H:%M:%S", localTime);
    
    // Add to transaction history file
    ofstream transFile("transactions_" + loggedAcc + ".txt", ios::app);
    if(transFile) {
        transFile << timeStr << " - " << transaction << endl;
        transFile.close();
    }
    
    transactionHistory = transaction;
    isTransactionMade = true;
}

void ATM::userMenu() {
    while(true) {
        system("cls");
        cout << "==========================================" << endl;
        cout << "        WELCOME, " << fullname << endl;
        cout << "        Account: " << loggedAcc << endl;
        cout << "==========================================" << endl;
        cout << "1. Check Balance" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. View Transaction History" << endl;
        cout << "5. Logout" << endl;
        cout << "==========================================" << endl;
        cout << "Enter your choice: ";
        
        if(!(cin >> option)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input!" << endl;
            system("pause");
            continue;
        }
        cin.ignore();
        
        switch(option) {
            case 1:
                checkBalance();
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                showTransactionHistory();
                break;
            case 5:
                cout << "Logging out..." << endl;
                system("pause");
                return;
            default:
                cout << "Invalid choice!" << endl;
                system("pause");
        }
    }
}

void ATM::checkBalance() {
    system("cls");
    cout << "==========================================" << endl;
    cout << "          ACCOUNT BALANCE" << endl;
    cout << "==========================================" << endl;
    
    int currentBalance = getCurrentBalance();
    cout << "Account Holder: " << fullname << endl;
    cout << "Account Number: " << loggedAcc << endl;
    cout << "Current Balance: NPR " << currentBalance << endl;
    cout << "==========================================" << endl;
    
    system("pause");
}

void ATM::deposit() {
    system("cls");
    cout << "==========================================" << endl;
    cout << "              DEPOSIT MONEY" << endl;
    cout << "==========================================" << endl;
    
    cout << "Current Balance: NPR " << getCurrentBalance() << endl;
    cout << "Enter amount to deposit: NPR ";
    
    if(!(cin >> depositAmount)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid amount!" << endl;
        system("pause");
        return;
    }
    cin.ignore();
    
    if(depositAmount <= 0) {
        cout << "Deposit amount must be positive!" << endl;
        system("pause");
        return;
    }
    
    int newBalance = getCurrentBalance() + depositAmount;
    updateBalance(newBalance);
    
    // Record transaction
    string trans = "Deposit - NPR " + to_string(depositAmount);
    addTransaction(trans);
    
    cout << "\nDeposit successful!" << endl;
    cout << "New Balance: NPR " << newBalance << endl;
    system("pause");
}

void ATM::withdraw() {
    system("cls");
    cout << "==========================================" << endl;
    cout << "             WITHDRAW MONEY" << endl;
    cout << "==========================================" << endl;
    
    int currentBalance = getCurrentBalance();
    cout << "Current Balance: NPR " << currentBalance << endl;
    cout << "Daily withdrawal limit remaining: NPR " << (35000 - dailyWithdrawLimit) << endl;
    cout << "Enter amount to withdraw: NPR ";
    
    if(!(cin >> withdrawAmount)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid amount!" << endl;
        system("pause");
        return;
    }
    cin.ignore();
    
    if(withdrawAmount <= 0) {
        cout << "Withdrawal amount must be positive!" << endl;
        system("pause");
        return;
    }
    
    if(withdrawAmount > currentBalance) {
        cout << "Insufficient balance!" << endl;
        system("pause");
        return;
    }
    
    if(dailyWithdrawLimit + withdrawAmount > 35000) {
        cout << "Exceeds daily withdrawal limit of NPR 35,000!" << endl;
        cout << "You can withdraw maximum NPR " << (35000 - dailyWithdrawLimit) << " today." << endl;
        system("pause");
        return;
    }
    
    if(withdrawAmount > 35000) {
        cout << "Cannot withdraw more than NPR 35,000 in a single transaction!" << endl;
        system("pause");
        return;
    }
    
    int newBalance = currentBalance - withdrawAmount;
    updateBalance(newBalance);
    dailyWithdrawLimit += withdrawAmount;
    
    // Record transaction
    string trans = "Withdrawal - NPR " + to_string(withdrawAmount);
    addTransaction(trans);
    
    cout << "\nWithdrawal successful!" << endl;
    cout << "Amount withdrawn: NPR " << withdrawAmount << endl;
    cout << "New Balance: NPR " << newBalance << endl;
    cout << "Daily withdrawal total: NPR " << dailyWithdrawLimit << endl;
    system("pause");
}

void ATM::showTransactionHistory() {
    system("cls");
    cout << "==========================================" << endl;
    cout << "       TRANSACTION HISTORY" << endl;
    cout << "==========================================" << endl;
    cout << "Account: " << loggedAcc << endl;
    cout << "Holder: " << fullname << endl;
    cout << "==========================================" << endl;
    
    ifstream transFile("transactions_" + loggedAcc + ".txt");
    if(!transFile) {
        cout << "No transaction history found." << endl;
    } else {
        string line;
        int count = 0;
        while(getline(transFile, line)) {
            cout << line << endl;
            count++;
        }
        if(count == 0) {
            cout << "No transactions found." << endl;
        }
        transFile.close();
    }
    
    cout << "==========================================" << endl;
    system("pause");
}
