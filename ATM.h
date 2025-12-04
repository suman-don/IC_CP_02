#ifndef ATM_H
#define ATM_H

#include<iostream>
#include<iomanip>
#include<sstream>
#include<fstream>
#include<ctime>
#include<string>

using namespace std;

class ATM {
private:
    string fullname, age, gender, dateofbirth, nationality, ph, acc, pin;
    string loggedAcc, loggedPin;
    int option;
    int balance = 0;
    int depositAmount, withdrawAmount, dailyWithdrawLimit = 0;
    string transactionHistory;
    bool isTransactionMade = false;
    
public:
    ATM();  // Constructor
    
    // Function declarations
    void createAccount();
    void login();
    void checkBalance();
    void deposit();
    void withdraw();
    void showTransactionHistory();
    void mainMenu();
    void userMenu();
    
private:
    bool verifyLogin(string acc, string pin);
    void updateBalance(int newBalance);
    int getCurrentBalance();
    void addTransaction(string transaction);
};

#endif
