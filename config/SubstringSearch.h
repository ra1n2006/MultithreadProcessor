#pragma once
#include <vector>
#include <string>
#include "LineStorage.h"

std::vector<int> searchSubstring(
    const LineStorage& data,
    int begin,
    int end,
    const std::string& s
);