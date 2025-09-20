#ifndef USERDTO_H
#define USERDTO_H

#include "oatpp/macro/codegen.hpp"
#include "oatpp/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class UserDto : public oatpp::DTO {
  
  DTO_INIT(UserDto, DTO)

  DTO_FIELD(Int64, id);
  DTO_FIELD(String, username);
  DTO_FIELD(String, password);
  DTO_FIELD(String, role) = "ROLE_USER";

};

#include OATPP_CODEGEN_END(DTO)

#endif /* USERDTO_H */