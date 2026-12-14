#ifndef WIND_ROSE_H
#define WIND_ROSE_H

#include <string>

struct WindRecord {
    int day;
    int month;
    std::string direction;
    double speed;
};

using WindPredicate = bool (*)(WindRecord*);

bool isWestOrNorth(WindRecord* record);
bool isAboveFive(WindRecord* record);
// Вызывающий освобождает массив, но не записи, на которые он ссылается.
WindRecord** filterRecords(WindRecord* records[], int size, WindPredicate check, int& resultSize);

using WindComparator = int (*)(WindRecord*, WindRecord*);
using WindSort = void (*)(WindRecord*[], int, WindComparator);

int compareBySpeedDescending(WindRecord* left, WindRecord* right);
int compareByDirectionAndDate(WindRecord* left, WindRecord* right);
void shakerSort(WindRecord* records[], int size, WindComparator compare);
void mergeSort(WindRecord* records[], int size, WindComparator compare);

#endif
