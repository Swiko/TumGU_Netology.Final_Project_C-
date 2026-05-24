#include "BankDatabase.h"
#include <iostream>
#include <fstream>
#include <iomanip>

// Реализация метода вывода шапки таблицы
void BankDatabase::printTableHeader() const {
    std::cout << "№    Номер счета    ФИО                           Баланс      Ставка  Дата откр.    Карта" << std::endl;
    std::cout << std::string(92, '-') << std::endl;
}

// Реализация метода загрузки базы данных из файла
void BankDatabase::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка открытия файла!" << std::endl;
        return;
    }
    accounts.clear();
    while (file.peek() != EOF) {
        BankAccount acc;
        acc.readFromFile(file);
        if (acc.getAccountNumber() != "") {
            accounts.push_back(acc);
        }
    }
    file.close();
}

// Реализация метода сохранения базы данных в файл
void BankDatabase::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка записи в файл!" << std::endl;
        return;
    }
    for (size_t i = 0; i < accounts.size(); i++) {
        accounts[i].writeToFile(file);
    }
    file.close();
}

// Реализация метода отображения всех записей базы данных
void BankDatabase::displayAll() const {
    if (accounts.empty()) {
        std::cout << "База данных пуста." << std::endl;
        return;
    }
    printTableHeader();
    for (size_t i = 0; i < accounts.size(); i++) {
        accounts[i].displayRow(i + 1);
    }
}

// Реализация метода добавления нового счета
void BankDatabase::addAccount(const BankAccount& acc) {
    accounts.push_back(acc);
}

// Реализация метода удаления счета по индексу
void BankDatabase::deleteAccount(int index) {
    int pos = index - 1;
    if (pos >= 0 && pos < static_cast<int>(accounts.size())) {
        accounts.erase(accounts.begin() + pos);
        std::cout << "Запись успешно удалена." << std::endl;
    }
    else {
        std::cout << "Неверный номер записи." << std::endl;
    }
}

// Реализация метода пузырьковой сортировки по номерам счетов
void BankDatabase::sortByAccountNumber() {
    if (accounts.size() < 2) return;
    for (size_t i = 0; i < accounts.size() - 1; i++) {
        for (size_t j = 0; j < accounts.size() - i - 1; j++) {
            if (accounts[j].getAccountNumber() > accounts[j + 1].getAccountNumber()) {
                BankAccount temp = accounts[j];
                accounts[j] = accounts[j + 1];
                accounts[j + 1] = temp;
            }
        }
    }
    std::cout << "База данных успешно отсортирована." << std::endl;
}

// Реализация метода поиска записи по номеру счета
void BankDatabase::searchByAccountNumber(const std::string& num) const {
    bool found = false;
    for (size_t i = 0; i < accounts.size(); i++) {
        if (accounts[i].getAccountNumber() == num) {
            if (!found) {
                printTableHeader();
            }
            accounts[i].displayRow(i + 1);
            found = true;
        }
    }
    if (!found) {
        std::cout << "Запись с таким номером не найдена." << std::endl;
    }
}

// Реализация метода выборки записей по временному диапазону
void BankDatabase::filterByDateRange(CDate start, CDate end) const {
    bool found = false;
    for (size_t i = 0; i < accounts.size(); i++) {
        CDate current = accounts[i].getOpenDate();
        if (isGreaterOrEqual(current, start) && isGreaterOrEqual(end, current)) {
            if (!found) {
                printTableHeader();
            }
            accounts[i].displayRow(i + 1);
            found = true;
        }
    }
    if (!found) {
        std::cout << "Записей в данном диапазоне дат не найдено." << std::endl;
    }
}

// Реализация метода поиска уникальных клиентов для пролонгации (Задача 1)
void BankDatabase::processTask1(CDate currentDate) {
    std::vector<std::string> uniqueNames;
    for (size_t i = 0; i < accounts.size(); i++) {
        CDate open = accounts[i].getOpenDate();
        long diffYears = currentDate.year - open.year;
        if (currentDate.month < open.month || (currentDate.month == open.month && currentDate.day < open.day)) {
            diffYears--;
        }
        if (diffYears >= 1) {
            std::string name = accounts[i].getFullName();
            bool alreadyExists = false;
            for (size_t j = 0; j < uniqueNames.size(); j++) {
                if (uniqueNames[j] == name) {
                    alreadyExists = true;
                    break;
                }
            }
            if (!alreadyExists) {
                uniqueNames.push_back(name);
            }
        }
    }
    if (uniqueNames.empty()) {
        std::cout << "Нет клиентов для пролонгации." << std::endl;
    }
    else {
        std::cout << "Список клиентов для пролонгации счетов:" << std::endl;
        for (size_t i = 0; i < uniqueNames.size(); i++) {
            std::cout << "- " << uniqueNames[i] << std::endl;
        }
    }
}

// Реализация метода прогнозирования начисления процентов (Задача 2)
void BankDatabase::processTask2(int months) {
    BankDatabase newDb;
    newDb.accounts = accounts;
    for (size_t i = 0; i < newDb.accounts.size(); i++) {
        float b = newDb.accounts[i].getBalance();
        float r = newDb.accounts[i].getInterestRate() / 100.0f;
        float newBalance = b * (1.0f + r * (months / 12.0f));
        newDb.accounts[i].setBalance(newBalance);
    }
    std::cout << "Создана копия БД с пересчитанными суммами на " << months << " месяцев вперед:" << std::endl;
    newDb.displayAll();
    newDb.saveToFile("database_future.csv");
    std::cout << "Новая БД сохранена в файл: database_future.csv" << std::endl;
}
