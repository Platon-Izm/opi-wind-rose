#include "file_reader.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

using namespace std;

int main(int argc, char* argv[]) {
    const string fileName = argc > 1 ? argv[1] : "data.txt";
    try {
        ifstream input(fileName);
        if (!input) throw runtime_error("Не удалось открыть файл " + fileName + '.');
        const auto records = readWindRecords(input);

        cout << "Лабораторная работа №8. Система контроля версий Git\n"
             << "Вариант 6 — Роза ветров\n"
             << "Автор: Платон Измайлович\n"
             << "Группа: 26ПИнж1д\n"
             << "Формат файла: день месяц направление скорость\n"
             << "Записей загружено: " << records.size() << '\n'
             << "День Месяц Направление Скорость\n";
        for (const auto& record : records) {
            cout << record.day << ' ' << record.month << ' ' << record.direction << ' '
                 << fixed << setprecision(2) << record.speed << " м/с\n";
        }
    } catch (const exception& error) {
        cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
