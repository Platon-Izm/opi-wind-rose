#include "file_reader.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>

using namespace std;

namespace {
void printRecords(WindRecord* const records[], int size) {
    if (size == 0) {
        cout << "Нет записей.\n";
        return;
    }
    cout << "День Месяц Направление Скорость\n";
    for (int i = 0; i < size; ++i) {
        const auto& record = *records[i];
        cout << record.day << ' ' << record.month << ' ' << record.direction << ' '
             << fixed << setprecision(2) << record.speed << " м/с\n";
    }
}

int readNumber(int minValue, int maxValue) {
    int value;
    if (!(cin >> value) || value < minValue || value > maxValue) {
        throw runtime_error("Введите целое число от " + to_string(minValue) +
                            " до " + to_string(maxValue) + '.');
    }
    return value;
}
}

int main(int argc, char* argv[]) {
    const string fileName = argc > 1 ? argv[1] : "data.txt";
    try {
        ifstream input(fileName);
        if (!input) throw runtime_error("Не удалось открыть файл " + fileName + '.');
        auto records = readWindRecords(input);

        cout << "Лабораторная работа №8. Система контроля версий Git\n"
             << "Вариант 6 — Роза ветров\n"
             << "Автор: Платон Измайлович\n"
             << "Группа: 26ПИнж1д\n"
             << "Формат файла: день месяц направление скорость\n"
             << "Записей загружено: " << records.size() << '\n';

        vector<WindRecord*> rows;
        rows.reserve(records.size());
        for (auto& record : records) rows.push_back(&record);
        const int size = static_cast<int>(rows.size());
        printRecords(rows.data(), size);

        for (;;) {
            cout << "\n1 — фильтрация; 2 — сортировка; 0 — выход\nВыбор: ";
            const int action = readNumber(0, 2);
            if (action == 0) return 0;
            if (action == 1) {
                cout << "1 — West/NorthWest/North; 2 — скорость строго больше 5 м/с\nВыбор: ";
                const WindPredicate predicates[]{isWestOrNorth, isAboveFive};
                const auto check = predicates[readNumber(1, 2) - 1];
                int resultSize;
                unique_ptr<WindRecord*[]> filtered(filterRecords(rows.data(), size, check, resultSize));
                printRecords(filtered.get(), resultSize);
            } else {
                cout << "Метод: 1 — шейкерный; 2 — слиянием\nВыбор: ";
                const WindSort methods[]{shakerSort, mergeSort};
                const auto sort = methods[readNumber(1, 2) - 1];
                cout << "Критерий: 1 — скорость по убыванию; 2 — направление, месяц, день по возрастанию\nВыбор: ";
                const WindComparator criteria[]{compareBySpeedDescending, compareByDirectionAndDate};
                const auto compare = criteria[readNumber(1, 2) - 1];
                auto sorted = rows;
                sort(sorted.data(), size, compare);
                printRecords(sorted.data(), size);
            }
        }
    } catch (const exception& error) {
        cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
