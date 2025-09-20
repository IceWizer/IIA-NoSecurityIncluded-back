#ifndef LOGGEDINDTO_H
#define LOGGEDINDTO_H

#include "oatpp/macro/codegen.hpp"
#include "oatpp/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoggedInDto : public oatpp::DTO {
  
  DTO_INIT(LoggedInDto, DTO)

  DTO_FIELD(String, token);
};

#include OATPP_CODEGEN_END(DTO)

#endif /* LOGGEDINDTO_H */