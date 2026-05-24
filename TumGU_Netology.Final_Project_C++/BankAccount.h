#pragma once
#include "CDate.h"
#include <string>
#include <iostream>
#include <fstream>

// Класс, инкапсулирующий данные и операции отдельного банковского счета
class BankAccount {
private:
    std::string accountNumber;
    std::string fullName;
    float balance;
    float interestRate;
    CDate openDate;
    bool hasCard;

public:
    // Конструктор по умолчанию для инициализации пустыми значениями
    BankAccount();

    // Конструктор с параметрами для создания заполненного счета
    BankAccount(std::string num, std::string name, float bal, float rate, CDate date, bool card);

    // Методы-геттеры для безопасного чтения приватных полей
    std::string getAccountNumber() const;
    std::string getFullName() const;
    float getBalance() const;
    float getInterestRate() const;
    CDate getOpenDate() const;
    bool getHasCard() const;

    // Метод-сеттер для изменения текущего баланса счета
    void setBalance(float newBalance);

    // Метод форматированного вывода данных счета в виде строки таблицы
    void displayRow(int pos) const;

    // Метод записи данных счета в файловый поток CSV
    void writeToFile(std::ofstream& file) const;

    // Метод чтения данных счета из файлового потока CSV
    void readFromFile(std::ifstream& file);
};
