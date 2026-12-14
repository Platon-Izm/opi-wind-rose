#include "file_reader.h"
#include "constants.h"

#include <cmath>
#include <sstream>
#include <stdexcept>
#include <string_view>

using namespace std;

namespace {
bool validDirection(string_view direction) {
    constexpr string_view directions[]{
        "North", "NorthEast", "East", "SouthEast",
        "South", "SouthWest", "West", "NorthWest"
    };
    for (auto value : directions) {
        if (value == direction) return true;
    }
    return false;
}
}

vector<WindRecord> readWindRecords(istream& input) {
    vector<WindRecord> records;
    string line;
    int lineNumber = 0;
    while (getline(input, line)) {
        if (++lineNumber > MAX_FILE_ROWS_COUNT) throw runtime_error("Файл содержит больше 100 строк.");
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.size() > MAX_STRING_SIZE) throw runtime_error("Строка длиннее 200 символов: " + to_string(lineNumber));
        if (line.empty()) continue;
        istringstream row(line);
        auto& record = records.emplace_back();
        string extra;
        if (!(row >> record.day >> record.month >> record.direction >> record.speed) || (row >> extra) ||
            record.day < 0 || record.month < 0 || !validDirection(record.direction) ||
            !isfinite(record.speed) || record.speed < 0) {
            throw runtime_error("Недопустимая запись в строке " + to_string(lineNumber) + '.');
        }
    }
    if (!input.eof()) throw runtime_error("Ошибка чтения файла.");
    return records;
}
