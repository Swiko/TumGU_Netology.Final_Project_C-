#include "BankDatabase.h"
#include <iostream>
#include <string>
#include <Windows.h>

// Главная точка входа в программу и управление интерактивным текстовым меню
int main() {
    // Настройка консоли операционной системы на работу с кодовой страницей Windows-1251
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    BankDatabase db;
    std::string filename = "database.csv";
    int choice;

    while (true) {
        std::cout << "\n=== МЕНЮ УПРАВЛЕНИЯ БД ===" << std::endl;
        std::cout << "1. Загрузка БД из файла" << std::endl;
        std::cout << "2. Просмотр БД в виде таблицы" << std::endl;
        std::cout << "3. Добавление новой записи" << std::endl;
        std::cout << "4. Удаление записи (по ее номеру)" << std::endl;
        std::cout << "5. Сохранение БД в файл" << std::endl;
        std::cout << "6. Сортировка БД по номеру счета" << std::endl;
        std::cout << "7. Поиск записи по номеру счета" << std::endl;
        std::cout << "8. Выборка по диапазону дат открытия" << std::endl;
        std::cout << "9. Задача 1: Список клиентов для пролонгации" << std::endl;
        std::cout << "10. Задача 2: Моделирование баланса на M месяцев" << std::endl;
        std::cout << "0. Выход из программы" << std::endl;
        std::cout << "Выберите пункт: ";

        // Валидация потока ввода для защиты от случайного ввода букв в меню
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка ввода! Введите число." << std::endl;
            continue;
        }
        std::cin.ignore(10000, '\n');

        if (choice == 0) {
            break;
        }

        switch (choice) {
        case 1: {
            db.loadFromFile(filename);
            std::cout << "Данные загружены из файла " << filename << std::endl;
            break;
        }
        case 2: {
            db.displayAll();
            break;
        }
        case 3: {
            std::string num, name;
            float bal, rate;
            CDate date;
            int cardInt;

            std::cout << "Введите номер счета: ";
            std::cin >> num;
            std::cin.ignore(10000, '\n');

            std::cout << "Введите ФИО клиента: ";
            std::getline(std::cin, name);

            std::cout << "Введите сумму на счету: ";
            std::cin >> bal;
            std::cout << "Введите процентную ставку: ";
            std::cin >> rate;
            std::cout << "Введите дату открытия (день месяц год через пробел): ";
            std::cin >> date.day >> date.month >> date.year;
            std::cout << "Привязана ли карта (1 - да, 0 - нет): ";
            std::cin >> cardInt;
            std::cin.ignore(10000, '\n');

            BankAccount acc(num, name, bal, rate, date, (cardInt == 1));
            db.addAccount(acc);
            std::cout << "Запись успешно добавлена в список." << std::endl;
            break;
        }
        case 4: {
            int index;
            std::cout << "Введите номер записи для удаления: ";
            std::cin >> index;
            std::cin.ignore(10000, '\n');
            db.deleteAccount(index);
            break;
        }
        case 5: {
            db.saveToFile(filename);
            std::cout << "Данные сохранены в файл " << filename << std::endl;
            break;
        }
        case 6: {
            db.sortByAccountNumber();
            break;
        }
        case 7: {
            std::string num;
            std::cout << "Введите номер счета для поиска: ";
            std::cin >> num;
            std::cin.ignore(10000, '\n');
            db.searchByAccountNumber(num);
            break;
        }
        case 8: {
            CDate start, end;
            std::cout << "Введите НАЧАЛО диапазона (день месяц год через пробел): ";
            std::cin >> start.day >> start.month >> start.year;
            std::cout << "Введите КОНЕЦ диапазона (день месяц год через пробел): ";
            std::cin >> end.day >> end.month >> end.year;
            std::cin.ignore(10000, '\n');
            db.filterByDateRange(start, end);
            break;
        }
        case 9: {
            CDate current;
            std::cout << "Введите текущую дату (день месяц год через пробел): ";
            std::cin >> current.day >> current.month >> current.year;
            std::cin.ignore(10000, '\n');
            db.processTask1(current);
            break;
        }
        case 10: {
            int months;
            std::cout << "Введите количество месяцев для расчета: ";
            std::cin >> months;
            std::cin.ignore(10000, '\n');
            db.processTask2(months);
            break;
        }
        default: {
            std::cout << "Неверный пункт меню!" << std::endl;
            break;
        }
        }
    }
    return 0;
}
