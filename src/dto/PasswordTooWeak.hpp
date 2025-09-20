#ifndef PASSWORDTOOWEAK_H
#define PASSWORDTOOWEAK_H

#include "oatpp/macro/codegen.hpp"
#include "oatpp/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class PasswordTooWeak : public oatpp::DTO {
  
  DTO_INIT(PasswordTooWeak, DTO)

  DTO_FIELD(String, message) = "Password is too weak";

};

#include OATPP_CODEGEN_END(DTO)

#endif /* PASSWORDTOOWEAK_H */