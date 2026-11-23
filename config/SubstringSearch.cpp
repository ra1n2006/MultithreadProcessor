#include <vector>
#include <string>
#include "SubstringSearch.h"

/**
 * Ищет подстроку в массиве строк
 * @param data ссылка на массив строк
 * @param s ссылка на подстроку, которую надо найти
 * @return result - массив индексов строк, содержащих подстроку s
 */
std::vector<int> searchSubstring(
    const std::vector<std::string>& data,
    const std::string& s)
{
    std::vector<int> result;

    for (int i = 0; i < data.size(); ++i) {
        if (data[i].find(s) != std::string::npos) {
            result.push_back(i);
        }
    }

    return result;
}

