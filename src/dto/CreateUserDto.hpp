#ifndef CREATEUSERDTO_H
#define CREATEUSERDTO_H

#include "oatpp/macro/codegen.hpp"
#include "oatpp/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

ENUM(Role, v_int32,
     VALUE(USER, 0, "ROLE_USER"),
     VALUE(ADMIN, 1, "ROLE_ADMIN")
)

class CreateUserDto : public oatpp::DTO {
  
  DTO_INIT(CreateUserDto, DTO)

  DTO_FIELD(String, username);
  DTO_FIELD(String, password);
  DTO_FIELD(Enum<Role>::AsString, role) = Role::USER;

};

#include OATPP_CODEGEN_END(DTO)

#endif /* CREATEUSERDTO_H */