//
// Created by flori on 16/09/2025.
//

#ifndef NOSECURITYINCLUDEDBACK_PASSHASHER_H
#define NOSECURITYINCLUDEDBACK_PASSHASHER_H

#include "dto/UserPasswordDto.hpp"

#include <cstdint>
#include <iostream>
#include <string>
#include "argon2.h"
#include <cstring>
#include <cstdint>
#include <stdio.h>
#include <iomanip>
#include <sstream>
#include <random>

class PassHasher {
public:
    static std::string make(std::string password);
    static bool match(UserPasswordDto user, std::string password);
};

#endif //NOSECURITYINCLUDEDBACK_PASSHASHER_H
