#ifndef WIND_ROSE_FILE_READER_H
#define WIND_ROSE_FILE_READER_H

#include "wind_rose.h"

#include <iosfwd>
#include <vector>

std::vector<WindRecord> readWindRecords(std::istream& input);

#endif
