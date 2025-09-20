#ifndef PASSWORDDTO_HPP
#define PASSWORDDTO_HPP

#include "oatpp/macro/codegen.hpp"
#include "oatpp/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class PasswordDto : public oatpp::DTO {

    DTO_INIT(PasswordDto, DTO)

    DTO_FIELD(String, password, "password123");

};

#include OATPP_CODEGEN_END(DTO)

#endif /* PASSWORDDTO_HPP */