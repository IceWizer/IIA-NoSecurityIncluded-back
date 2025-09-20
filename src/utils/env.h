//
// Created by icewize on 9/18/25.
//

#ifndef NOSECURITYINCLUDEDBACK_ENV_H
#define NOSECURITYINCLUDEDBACK_ENV_H

#include <cstdlib>
#include <string>

class Env {
public:
    Env() {

        databaseUrl = "postgresql://nosecurityincluded:nosecurityincluded@db:5432/nosecurityincluded";
    }

    std::string getDatabaseUrl() {
        return databaseUrl;
    }

private:
    std::string databaseUrl;

};

#endif //NOSECURITYINCLUDEDBACK_ENV_H
