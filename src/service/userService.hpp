
#ifndef EXAMPLE_POSTGRESQL_USERSERVICE_HPP
#define EXAMPLE_POSTGRESQL_USERSERVICE_HPP

#include "db/UserClient.hpp"

#include "dto/CreateUserDto.hpp"
#include "dto/LoggedInDto.hpp"
#include "dto/LoginDto.hpp"
#include "dto/UserDto.h"

#include "passHasher.h"

#include "oatpp/web/protocol/http/Http.hpp"
#include "oatpp/macro/component.hpp"

#include "jwt-cpp/jwt.h"

class UserService {
private:
  typedef oatpp::web::protocol::http::Status Status;
  
  OATPP_COMPONENT(std::shared_ptr<UserClient>, m_database); // Inject database component
public:

  oatpp::Object<UserDto> createUser(const oatpp::Object<CreateUserDto>& dto);
  oatpp::Object<LoggedInDto> login(const oatpp::Object<LoginDto>& dto);

};

#endif //EXAMPLE_POSTGRESQL_USERSERVICE_HPP