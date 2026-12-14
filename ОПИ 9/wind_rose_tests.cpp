#include "processing.h"

#include <cmath>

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
}

#ifdef WIND_NATIVE_TESTS
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(WindRoseTests) {
public:
    TEST_METHOD(OnlySelectedMonth) { Assert::IsTrue(onlySelectedMonth()); }
    TEST_METHOD(FractionalAverage) { Assert::IsTrue(fractionalAverage()); }
    TEST_METHOD(ZeroWind) { Assert::IsTrue(zeroWind()); }
};
#else
int main(int argc, char* argv[]) {
    if (argc != 2) return 2;
    const struct { string_view name; bool (*run)(); } cases[]{
        {"OnlySelectedMonth", onlySelectedMonth},
        {"FractionalAverage", fractionalAverage},
        {"ZeroWind", zeroWind},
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
