#pragma once

// Структура для представления и хранения даты
struct CDate {
    unsigned short int year;
    unsigned short int month;
    unsigned short int day;
};

// Функция сравнения двух дат для проверки временных диапазонов
bool isGreaterOrEqual(CDate d1, CDate d2);
