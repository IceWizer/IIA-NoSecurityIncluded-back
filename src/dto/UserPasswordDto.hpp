#ifndef USERPASSWORDDTO_H
#define USERPASSWORDDTO_H

#include "oatpp/macro/codegen.hpp"
#include "oatpp/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class UserPasswordDto : public oatpp::DTO {
  
  DTO_INIT(UserPasswordDto, DTO)

  DTO_FIELD(String, password);
};

#include OATPP_CODEGEN_END(DTO)

#endif /* USERPASSWORDDTO_H */