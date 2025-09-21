#ifndef LOGINDTO_H
#define LOGINDTO_H

#include "oatpp/macro/codegen.hpp"
#include "oatpp/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoginDto : public oatpp::DTO {
  
  DTO_INIT(LoginDto, DTO)

  DTO_FIELD(String, username);
  DTO_FIELD(String, password);

};

#include OATPP_CODEGEN_END(DTO)

#endif /* LOGINDTO_H */