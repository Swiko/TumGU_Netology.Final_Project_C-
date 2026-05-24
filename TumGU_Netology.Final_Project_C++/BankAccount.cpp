#include "BankAccount.h"
#include <iomanip>

// Реализация функции сравнения дат
bool isGreaterOrEqual(CDate d1, CDate d2) {
    if (d1.year != d2.year) return d1.year > d2.year;
    if (d1.month != d2.month) return d1.month > d2.month;
    return d1.day >= d2.day;
}

// Реализация конструктора по умолчанию
BankAccount::BankAccount() {
    accountNumber = "";
    fullName = "";
    balance = 0.0f;
    interestRate = 0.0f;
    openDate = { 0, 0, 0 };
    hasCard = false;
}

// Реализация конструктора с параметрами
BankAccount::BankAccount(std::string num, std::string name, float bal, float rate, CDate date, bool card) {
    accountNumber = num;
    fullName = name;
    balance = bal;
    interestRate = rate;
    openDate = date;
    hasCard = card;
}

// Реализация методов доступа к данным
std::string BankAccount::getAccountNumber() const { return accountNumber; }
std::string BankAccount::getFullName() const { return fullName; }
float BankAccount::getBalance() const { return balance; }
float BankAccount::getInterestRate() const { return interestRate; }
CDate BankAccount::getOpenDate() const { return openDate; }
bool BankAccount::getHasCard() const { return hasCard; }
void BankAccount::setBalance(float newBalance) { balance = newBalance; }

// Реализация метода табличного вывода данных
void BankAccount::displayRow(int pos) const {
    std::cout << std::left << std::setw(5) << pos
        << std::setw(15) << accountNumber
        << std::setw(30) << fullName
        << std::setw(12) << std::fixed << std::setprecision(2) << balance
        << std::setw(8) << interestRate
        << std::right << std::setfill('0')
        << std::setw(2) << openDate.day << "."
        << std::setw(2) << openDate.month << "."
        << openDate.year << std::setfill(' ') << "   "
        << (hasCard ? "Да" : "Нет") << std::endl;
}

// Реализация метода записи в файл
void BankAccount::writeToFile(std::ofstream& file) const {
    file << accountNumber << ";" << fullName << ";" << balance << ";"
        << interestRate << ";" << openDate.day << ";" << openDate.month << ";"
        << openDate.year << ";" << hasCard << "\n";
}

// Реализация метода чтения из файла
void BankAccount::readFromFile(std::ifstream& file) {
    std::string temp;
    std::getline(file, accountNumber, ';');
    std::getline(file, fullName, ';');
    std::getline(file, temp, ';'); balance = std::stof(temp);
    std::getline(file, temp, ';'); interestRate = std::stof(temp);
    std::getline(file, temp, ';'); openDate.day = std::stoi(temp);
    std::getline(file, temp, ';'); openDate.month = std::stoi(temp);
    std::getline(file, temp, ';'); openDate.year = std::stoi(temp);
    std::getline(file, temp);
    hasCard = (temp == "1");
}
