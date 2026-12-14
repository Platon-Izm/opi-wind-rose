#ifndef WIND_ROSE_PROCESSING_H
#define WIND_ROSE_PROCESSING_H

#include "../ОПИ 8/wind_rose.h"

#include <optional>
#include <vector>

// nullopt означает, что за выбранный месяц нет записей.
// Месяц вне 1–12 или недопустимая скорость в этом месяце — invalid_argument.
std::optional<double> averageWindSpeedForMonth(const std::vector<WindRecord>& records, int month);

#endif
