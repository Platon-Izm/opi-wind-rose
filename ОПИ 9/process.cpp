#include "processing.h"

#include <cmath>
#include <stdexcept>

using namespace std;

optional<double> averageWindSpeedForMonth(const vector<WindRecord>& records, int month) {
    if (month < 1 || month > 12) throw invalid_argument("Месяц должен быть в диапазоне от 1 до 12.");

    double mean = 0.0;
    int count = 0;
    for (const auto& record : records) {
        if (record.month != month) continue;
        if (!isfinite(record.speed) || record.speed < 0) {
            throw invalid_argument("Скорость ветра должна быть конечной и неотрицательной.");
        }
        // Текущее среднее не переполняется при суммировании больших скоростей.
        mean += (record.speed - mean) / ++count;
    }
    if (count == 0) return nullopt;
    return mean;
}
