#pragma once
#include <string>
#include <vector>

struct LineStorage {
    std::string buffer;
    std::vector<int> offsets;

    int size() const {
        return offsets.size();
    }
};