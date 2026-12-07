#include <vector>
#include <string>
#include <cstring>
#include "SubstringSearch.h"

std::vector<int> searchSubstring(
    const LineStorage& data,
    int begin,
    int end,
    const std::string& s
) {
    std::vector<int> result;

    for (int i = begin; i < end; i++) {
        const char* text = data.buffer.c_str() + data.offsets[i]; // начало строки i

        if (strstr(text, s.c_str()) != nullptr) {  // нашли подстроку
            result.push_back(i - begin);
        }
    }

    return result;
}


