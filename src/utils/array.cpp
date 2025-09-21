#include "array.h"

std::string Array::implode(const std::string &separator, const std::vector<std::string> &array) {
    if (array.empty()) {
        return "";
    }
    std::ostringstream result;
    auto it = array.begin();
    result << *it;
    for (++it; it != array.end(); ++it) {
        result << separator << *it;
    }
    return result.str();
}