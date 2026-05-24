#pragma once
#include "BankAccount.h"
#include <vector>
#include <string>

// Класс для управления коллекцией счетов и выполнения операций над базой данных
class BankDatabase {
private:
    std::vector<BankAccount> accounts;

    // Вспомогательный метод вывода верхней шапки таблицы
    void printTableHeader() const;

public:
    // Метод загрузки массива данных из внешнего файла CSV
    void loadFromFile(const std::string& filename);

    // Метод сохранения текущего массива данных во внешний файл CSV
    void saveToFile(const std::string& filename);

    // Метод вывода всех существующих записей в виде единой таблицы
    void displayAll() const;

    // Метод добавления нового объекта счета в массив данных
    void addAccount(const BankAccount& acc);

    // Метод удаления записи из массива по ее порядковому номеру
    void deleteAccount(int index);

    // Метод сортировки записей по возрастанию расчетных номеров счетов
    void sortByAccountNumber();

    // Метод поиска и вывода записей по точному совпадению расчетного номера
    void searchByAccountNumber(const std::string& num) const;

    // Метод фильтрации и вывода записей, попадающих в диапазон дат открытия
    void filterByDateRange(CDate start, CDate end) const;

    // Метод выполнения Задачи 1: получение списка уникальных ФИО клиентов для пролонгации
    void processTask1(CDate currentDate);

    // Метод выполнения Задачи 2: моделирование изменения балансов на заданное число месяцев
    void processTask2(int months);
};
