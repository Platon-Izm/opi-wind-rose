#include "processing.h"
#include "../ОПИ 8/file_reader.h"

#include <array>
#include <cmath>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>

#ifdef WIND_NATIVE_TESTS
#include <CppUnitTest.h>
#else
#include <iostream>
#include <string_view>
#endif

using namespace std;

namespace {
bool matches(optional<double> actual, double expected) {
    return actual && abs(*actual - expected) < 1e-9;
}

bool onlySelectedMonth() {
    const vector<WindRecord> records{{1, 6, "North", 2.0}, {2, 6, "West", 6.0}, {3, 7, "East", 100.0}};
    return matches(averageWindSpeedForMonth(records, 6), 4.0);
}

bool fractionalAverage() {
    const vector<WindRecord> records{{1, 1, "North", 2.25}, {2, 1, "South", 4.75}};
    return matches(averageWindSpeedForMonth(records, 1), 3.5);
}

bool zeroWind() {
    const vector<WindRecord> records{{30, 12, "North", 0.0}, {31, 12, "West", 0.0}};
    return matches(averageWindSpeedForMonth(records, 12), 0.0);
}

bool emptyMonth() {
    const vector<WindRecord> records{{1, 1, "West", 2.0}};
    return !averageWindSpeedForMonth(records, 2) && !averageWindSpeedForMonth({}, 1);
}

bool invalidMonth() {
    for (int month : {0, 13}) {
        try {
            averageWindSpeedForMonth({}, month);
            return false;
        } catch (const invalid_argument&) {
        }
    }
    return true;
}

bool largeSpeeds() {
    const double high = numeric_limits<double>::max();
    const vector<WindRecord> records{{1, 1, "West", high}, {2, 1, "North", high}};
    const auto actual = averageWindSpeedForMonth(records, 1);
    return actual && *actual == high;
}

bool directionFilter() {
    WindRecord west{1, 1, "West", 0.0}, east{2, 1, "East", 9.0},
               northWest{3, 1, "NorthWest", 2.0}, north{4, 1, "North", 1.0};
    WindRecord* rows[]{&west, &east, &northWest, &north};
    int count;
    unique_ptr<WindRecord*[]> result(filterRecords(rows, 4, isWestOrNorth, count));
    return count == 3 && result[0] == &west && result[1] == &northWest && result[2] == &north;
}

bool speedFilter() {
    WindRecord slow{1, 1, "West", 4.0}, threshold{2, 1, "North", 5.0}, fast{3, 1, "East", 5.1};
    WindRecord* rows[]{&slow, &threshold, &fast};
    int count;
    unique_ptr<WindRecord*[]> result(filterRecords(rows, 3, isAboveFive, count));
    return count == 1 && result[0] == &fast;
}

bool sortsByBothCriteria() {
    WindRecord a{8, 2, "West", 5.0}, b{3, 1, "North", 8.0},
               c{2, 1, "West", 1.0}, d{1, 1, "West", 3.0};
    for (WindSort sort : {shakerSort, mergeSort}) {
        array<WindRecord*, 4> rows{&a, &b, &c, &d};
        sort(rows.data(), static_cast<int>(rows.size()), compareBySpeedDescending);
        if (rows != array<WindRecord*, 4>{&b, &a, &d, &c}) return false;
        sort(rows.data(), static_cast<int>(rows.size()), compareByDirectionAndDate);
        if (rows != array<WindRecord*, 4>{&b, &d, &c, &a}) return false;
    }
    return true;
}

bool readsNonnegativeDate() {
    istringstream input("0 0 West 5.0\r\n");
    const auto records = readWindRecords(input);
    return records.size() == 1 && records[0].day == 0 && records[0].month == 0 &&
           records[0].direction == "West" && records[0].speed == 5.0;
}
}

#ifdef WIND_NATIVE_TESTS
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(WindRoseTests) {
public:
    TEST_METHOD(OnlySelectedMonth) { Assert::IsTrue(onlySelectedMonth()); }
    TEST_METHOD(FractionalAverage) { Assert::IsTrue(fractionalAverage()); }
    TEST_METHOD(ZeroWind) { Assert::IsTrue(zeroWind()); }
    TEST_METHOD(EmptyMonth) { Assert::IsTrue(emptyMonth()); }
    TEST_METHOD(InvalidMonth) { Assert::IsTrue(invalidMonth()); }
    TEST_METHOD(LargeSpeeds) { Assert::IsTrue(largeSpeeds()); }
    TEST_METHOD(DirectionFilter) { Assert::IsTrue(directionFilter()); }
    TEST_METHOD(SpeedFilter) { Assert::IsTrue(speedFilter()); }
    TEST_METHOD(SortsByBothCriteria) { Assert::IsTrue(sortsByBothCriteria()); }
    TEST_METHOD(ReadsNonnegativeDate) { Assert::IsTrue(readsNonnegativeDate()); }
};
#else
int main(int argc, char* argv[]) {
    if (argc != 2) return 2;
    const struct { string_view name; bool (*run)(); } cases[]{
        {"OnlySelectedMonth", onlySelectedMonth},
        {"FractionalAverage", fractionalAverage},
        {"ZeroWind", zeroWind},
        {"EmptyMonth", emptyMonth},
        {"InvalidMonth", invalidMonth},
        {"LargeSpeeds", largeSpeeds},
        {"DirectionFilter", directionFilter},
        {"SpeedFilter", speedFilter},
        {"SortsByBothCriteria", sortsByBothCriteria},
        {"ReadsNonnegativeDate", readsNonnegativeDate},
    };
    for (const auto& test : cases) {
        if (test.name != argv[1]) continue;
        if (test.run()) return 0;
        cerr << "Не выполнено условие теста: " << test.name << '\n';
        return 1;
    }
    cerr << "Неизвестный тест: " << argv[1] << '\n';
    return 2;
}
#endif
