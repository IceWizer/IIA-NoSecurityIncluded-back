//
// Created by flori on 16/09/2025.
//

#include "passHasher.h"

#include <iostream>
#include <string>
#include "argon2.h"
#include <cstring>
#include <cstdint>
#include <stdio.h>
#include <iomanip>
#include <sstream>
#include <random>

#define SALTLEN 16
#define HASHLEN 32
#define PWD "password"

std::string PassHasher::make(std::string password) {
    // Example password and salt
    const char *pwd = password.c_str();
    const char *salt = "asdfghjkasdfghjk";

    // Parameters
    uint32_t t_cost = 2; // Number of iterations
    uint32_t m_cost = 65536; // Memory usage in kibibytes (64 MB)
    uint32_t parallelism = 4; // Number of threads

    // Hash parameters
    size_t pwdlen = strlen(pwd);
    size_t saltlen = strlen(salt);
    size_t hashlen = 32; // Desired hash length
    size_t encodedlen = 128; // Size of the encoded hash buffer

    // Buffer for encoded hash
    char encoded[encodedlen];

    // Call the function
    int result = argon2i_hash_encoded(t_cost, m_cost, parallelism,
                                    (const void *)pwd, pwdlen,
                                    (const void *)salt, saltlen,
                                    hashlen, encoded, encodedlen);

    // Check if successful
    if (result == ARGON2_OK) {
        return std::string(encoded);
    } else {
        throw std::runtime_error(argon2_error_message(result));
    }
}

bool PassHasher::match(UserDto user, std::string password) {
    return false;
}
