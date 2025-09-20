//
// Created by flori on 16/09/2025.
//

#ifndef NOSECURITYINCLUDEDBACK_PASSHASHER_H
#define NOSECURITYINCLUDEDBACK_PASSHASHER_H

#include <iostream>

#include "dto/UserDto.h"
#include <cstdint>

class PassHasher {
public:
    static std::string make(std::string password);
    static bool match(UserDto user, std::string password);
};

#endif //NOSECURITYINCLUDEDBACK_PASSHASHER_H
