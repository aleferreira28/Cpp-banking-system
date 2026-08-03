#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
using namespace std;

// Base abstract class for polymorphic operations
class Operation {
public:
    virtual void execute(int amount, const string& currencyFrom, const string& currencyTo = "") = 0;
    virtual ~Operation() {}
};

class Money {
public:
    Money() : dolar(0), guarani(0), peso(0), real(0) {}

    int ATMDeposit(int moneyValue, const string& currency);
    int ATMExtraction(int moneyValue, const string& currency);
    int ATMExchange(int moneyValue, const string& fromCurrency, const string& toCurrency);
    void ATMShowMoney();

    void printReceipt(const string& operation, int amount,
                      const string& detail);

private:
    int dolar;
    int guarani;
    int peso;
    int real;
};

// Deposit operation (polymorphic)
class DepositOperation : public Operation {
    Money &account;
public:
    DepositOperation(Money &acc) : account(acc) {}
    void execute(int amount, const string& currencyFrom, const string& currencyTo = "") override {
        account.ATMDeposit(amount, currencyFrom);
    }
};

// Extraction operation (polymorphic)
class ExtractionOperation : public Operation {
    Money &account;
public:
    ExtractionOperation(Money &acc) : account(acc) {}
    void execute(int amount, const string& currencyFrom, const string& currencyTo = "") override {
        account.ATMExtraction(amount, currencyFrom);
    }
};

// Exchange operation (polymorphic)
class ExchangeOperation : public Operation {
    Money &account;
public:
    ExchangeOperation(Money &acc) : account(acc) {}
    void execute(int amount, const string& fromCurrency, const string& toCurrency = "") override {
        account.ATMExchange(amount, fromCurrency, toCurrency);
    }
};

// -------- Money methods --------

int Money::ATMDeposit(int moneyValue, const string& currency) {
    if (currency == "USD") {
        dolar += moneyValue;
    } else if (currency == "PYG") {
        guarani += moneyValue;
    } else if (currency == "ARS") {
        peso += moneyValue;
    } else if (currency == "BRL") {
        real += moneyValue;
    } else {
        cout << "Currency not recognized." << endl;
        return 0;
    }
    cout << "You have successfully deposited " << moneyValue << " " << currency << endl;

    printReceipt("Deposit", moneyValue, currency);
    return 1;
}

int Money::ATMExtraction(int moneyValue, const string& currency) {
    bool success = false;

    if (currency == "USD") {
        if (moneyValue <= dolar) { dolar -= moneyValue; success = true; }
    } else if (currency == "PYG") {
        if (moneyValue <= guarani) { guarani -= moneyValue; success = true; }
    } else if (currency == "ARS") {
        if (moneyValue <= peso) { peso -= moneyValue; success = true; }
    } else if (currency == "BRL") {
        if (moneyValue <= real) { real -= moneyValue; success = true; }
    } else {
        cout << "Currency not recognized." << endl;
        return 0;
    }

    if (success) {
        cout << "Withdrawal successful." << endl;
        printReceipt("Extraction", moneyValue, currency);
        return 1;
    } else {
        cout << "Insufficient funds." << endl;
        return 0;
    }
}

int Money::ATMExchange(int moneyValue, const string& fromCurrency, const string& toCurrency) {
    double usdValue = 0;

    // Convert source currency to USD
    if (fromCurrency == "USD") {
        if (moneyValue > dolar) {
            cout << "Insufficient funds." << endl;
            return 0;
        }
        dolar -= moneyValue;
        usdValue = moneyValue;
    }
    else if (fromCurrency == "PYG") {
        if (moneyValue > guarani) {
            cout << "Insufficient funds." << endl;
            return 0;
        }
        guarani -= moneyValue;
        usdValue = moneyValue / 6100.0;
    }
    else if (fromCurrency == "ARS") {
        if (moneyValue > peso) {
            cout << "Insufficient funds." << endl;
            return 0;
        }
        peso -= moneyValue;
        usdValue = moneyValue / 1000.0;
    }
    else if (fromCurrency == "BRL") {
        if (moneyValue > real) {
            cout << "Insufficient funds." << endl;
            return 0;
        }
        real -= moneyValue;
        usdValue = moneyValue / 5.0;
    }
    else {
        cout << "Source currency not recognized." << endl;
        return 0;
    }

    // Convert USD to target currency
    if (toCurrency == "USD") {
        dolar += static_cast<int>(usdValue);
    }
    else if (toCurrency == "PYG") {
        guarani += static_cast<int>(usdValue * 6100);
    }
    else if (toCurrency == "ARS") {
        peso += static_cast<int>(usdValue * 1000);
    }
    else if (toCurrency == "BRL") {
        real += static_cast<int>(usdValue * 5);
    }
    else {
        cout << "Target currency not recognized." << endl;
        return 0;
    }

    cout << "Exchange completed successfully: " << moneyValue
         << " " << fromCurrency << " -> " << toCurrency << endl;

    string detail = fromCurrency + " -> " + toCurrency;
    printReceipt("Exchange", moneyValue, detail);
    return 1;
}

void Money::ATMShowMoney() {
    cout << "------------------------------" << endl;
    cout << "Current balances:" << endl;
    cout << "USD: " << dolar << endl;
    cout << "PYG: " << guarani << endl;
    cout << "ARS: " << peso << endl;
    cout << "BRL: " << real << endl;
    cout << "------------------------------" << endl;
}

void Money::printReceipt(const string& operation, int amount,
                         const string& detail) {
    ofstream file("receipt.txt", ios::app);
    time_t now = time(0);

    file << "----- RECEIPT -----\n";
    file << "Date: " << ctime(&now);
    file << "Operation: " << operation << "\n";
    file << "Amount: " << amount << "\n";
    file << "Detail: " << detail << "\n";
    file << "Balances -> USD: " << dolar
         << ", PYG: " << guarani
         << ", ARS: " << peso
         << ", BRL: " << real << "\n";
    file << "-------------------\n\n";

    file.close();
}

// -------- main --------

int main() {
    Money account;
    int condition;
    int amountMoney;
    string fromCurrency, toCurrency;

    while (true) {
        cout << "------------------------------" << endl;
        cout << "Welcome to the ATM simulation!" << endl;
        cout << "Please select the type of operation you want to perform:" << endl;
        cout << "1. Deposit" << endl;
        cout << "2. Extraction" << endl;
        cout << "3. Exchange" << endl;
        cout << "4. Show money" << endl;
        cout << "5. Exit" << endl;
        cout << "------------------------------" << endl;
        cin >> condition;

        if (condition == 5) {
            cout << "Goodbye!" << endl;
            break;
        }

        switch (condition) {
        case 1: {
            cout << "You have selected Deposit" << endl;
            cout << "Enter currency (USD / PYG / ARS / BRL): ";
            cin >> fromCurrency;
            cout << "Enter amount: ";
            cin >> amountMoney;

            DepositOperation op(account);
            op.execute(amountMoney, fromCurrency);
            break;
        }
        case 2: {
            cout << "You have selected Extraction" << endl;
            cout << "Enter currency (USD / PYG / ARS / BRL): ";
            cin >> fromCurrency;
            cout << "Enter amount: ";
            cin >> amountMoney;

            ExtractionOperation op(account);
            op.execute(amountMoney, fromCurrency);
            break;
        }
        case 3: {
            cout << "You have selected Exchange" << endl;
            cout << "Enter source currency (USD / PYG / ARS / BRL): ";
            cin >> fromCurrency;
            cout << "Enter target currency (USD / PYG / ARS / BRL): ";
            cin >> toCurrency;
            cout << "Enter amount in source currency: ";
            cin >> amountMoney;

            ExchangeOperation op(account);
            op.execute(amountMoney, fromCurrency, toCurrency);
            break;
        }
        case 4: {
            account.ATMShowMoney();
            break;
        }
        default:
            cout << "Invalid option." << endl;
        }

        cout << "Receipt saved to 'receipt.txt'." << endl;
    }

    return 0;
}