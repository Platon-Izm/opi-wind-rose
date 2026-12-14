#include "wind_rose.h"

#include <algorithm>
#include <memory>
#include <tuple>
#include <utility>

using namespace std;

namespace {
void mergeRange(WindRecord** first, WindRecord** last, WindRecord** buffer, WindComparator compare) {
    if (last - first < 2) return;
    auto middle = first + (last - first) / 2;
    mergeRange(first, middle, buffer, compare);
    mergeRange(middle, last, buffer, compare);
    auto left = first;
    auto right = middle;
    auto out = buffer;
    while (left != middle && right != last) {
        *out++ = compare(*left, *right) <= 0 ? *left++ : *right++;
    }
    out = copy(left, middle, out);
    out = copy(right, last, out);
    copy(buffer, out, first);
}
}

bool isWestOrNorth(WindRecord* record) {
    return record->direction == "West" || record->direction == "NorthWest" ||
           record->direction == "North";
}

bool isAboveFive(WindRecord* record) {
    return record->speed > 5.0;
}

WindRecord** filterRecords(WindRecord* records[], int size, WindPredicate check, int& resultSize) {
    unique_ptr<WindRecord*[]> result(new WindRecord*[size]);
    resultSize = 0;
    for (int i = 0; i < size; ++i) {
        if (check(records[i])) result[resultSize++] = records[i];
    }
    return result.release();
}

int compareBySpeedDescending(WindRecord* left, WindRecord* right) {
    return (left->speed < right->speed) - (left->speed > right->speed);
}

int compareByDirectionAndDate(WindRecord* left, WindRecord* right) {
    const auto a = tie(left->direction, left->month, left->day);
    const auto b = tie(right->direction, right->month, right->day);
    return (b < a) - (a < b);
}

void shakerSort(WindRecord* records[], int size, WindComparator compare) {
    for (int left = 0, right = size - 1; left < right; ++left, --right) {
        bool swapped = false;
        for (int i = left; i < right; ++i) {
            if (compare(records[i], records[i + 1]) <= 0) continue;
            swap(records[i], records[i + 1]);
            swapped = true;
        }
        if (!swapped) return;
        for (int i = right - 1; i > left; --i) {
            if (compare(records[i - 1], records[i]) > 0) swap(records[i - 1], records[i]);
        }
    }
}

void mergeSort(WindRecord* records[], int size, WindComparator compare) {
    if (size < 2) return;
    unique_ptr<WindRecord*[]> buffer(new WindRecord*[size]);
    mergeRange(records, records + size, buffer.get(), compare);
}
