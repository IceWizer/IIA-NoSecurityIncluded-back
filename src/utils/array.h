#ifndef ARRAY_H
#define ARRAY_H

#include <vector>
#include <string>
#include <sstream>

class Array {
public:
    static std::string implode(const std::string &separator, const std::vector<std::string> &array);
};

#endif
