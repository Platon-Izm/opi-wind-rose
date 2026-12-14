#ifndef WIND_ROSE_H
#define WIND_ROSE_H

#include <string>

struct WindRecord {
    int day;
    int month;
    std::string direction;
    double speed;
};

#endif
