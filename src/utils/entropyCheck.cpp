#include "entropyCheck.h"

bool EntropyCheck::check(const std::string& password) {
    return entropy(password) >= 100;
}

float EntropyCheck::entropy(const std::string& password) {
    float effectiveEntropy = 0;
    float classes = classesEntropy(password);
    float shannon = shannonEntropy(password);
    effectiveEntropy = std::max(
        std::min(classes, shannon), 
        std::min(classes, shannon + 20)
    );
    effectiveEntropy = std::min(effectiveEntropy, 100.0f);
    return effectiveEntropy;
}

float EntropyCheck::classesEntropy(const std::string& password) {
    int classes = 0;
    bool hasLower = false;
    bool hasUpper = false;
    bool hasDigit = false;
    bool hasSpecial = false;
    bool hasSpace = false;

    for (char c : password) {
        if (islower(c)) hasLower = true;
        if (isupper(c)) hasUpper = true;
        if (isdigit(c)) hasDigit = true;
        if (!isalnum(c)) hasSpecial = true;
        if (c == ' ') hasSpace = true;
        if (hasLower && hasUpper && hasDigit && hasSpecial && hasSpace) break;
    }
    
    if (hasLower) classes += 26;
    if (hasUpper) classes += 26;
    if (hasDigit) classes += 10;
    if (hasSpecial) classes += 32;
    if (hasSpace) classes += 1;

    return std::log2f(classes) * password.length();
}

float EntropyCheck::shannonEntropy(const std::string& password) {
    float entropy = 0;
    std::map<char, int> freq = frequency(password);
    int length = password.length();

    for (auto& [c, count] : freq) {
        float p = (float)count / length;
        entropy -= p * std::log2f(p);
    }

    return entropy * length;
}

std::map<char, int> EntropyCheck::frequency(const std::string& password) {
    std::map<char, int> freq = {};

    for (char c : password) {
        freq[c] = (freq.find(c) == freq.end()) * 1 +
            (freq.find(c) != freq.end()) * (freq[c] + 1);
    }

    return freq;
}