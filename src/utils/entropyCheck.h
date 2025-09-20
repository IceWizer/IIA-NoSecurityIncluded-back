//
// Created by flori on 16/09/2025.
//

#ifndef NOSECURITYINCLUDEDBACK_ENTROPYCHECK_H
#define NOSECURITYINCLUDEDBACK_ENTROPYCHECK_H

#include <string>
#include <map>
#include <cmath>

class EntropyCheck {
public:
    static bool check(const std::string& password);

private:
    static float entropy(const std::string& password);
    static float classesEntropy(const std::string& password);
    static float shannonEntropy(const std::string& password);
    static std::map<char, int> frequency(const std::string& password);
};

#endif //NOSECURITYINCLUDEDBACK_ENTROPYCHECK_H