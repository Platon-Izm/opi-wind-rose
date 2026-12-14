#include "wind_rose.h"

#include <memory>

using namespace std;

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
