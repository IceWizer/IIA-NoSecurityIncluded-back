
#ifndef EXAMPLE_POSTGRESQL_USERSERVICE_HPP
#define EXAMPLE_POSTGRESQL_USERSERVICE_HPP

#include "db/UserClient.hpp"
#include "dto/CreateUserDto.hpp"
#include "dto/UserDto.h"

#include "oatpp/web/protocol/http/Http.hpp"
#include "oatpp/macro/component.hpp"

class UserService {
private:
  typedef oatpp::web::protocol::http::Status Status;
  
  OATPP_COMPONENT(std::shared_ptr<UserClient>, m_database); // Inject database component
public:

  oatpp::Object<UserDto> createUser(const oatpp::Object<CreateUserDto>& dto);
  // oatpp::Object<UserDto> updateUser(const oatpp::Object<UserDto>& dto);
  // oatpp::Object<UserDto> getUserById(const oatpp::String& id);
  // oatpp::Object<PageDto<oatpp::Object<UserDto>>> getAllUsers(const oatpp::UInt32& offset, const oatpp::UInt32& limit);
  // oatpp::Object<StatusDto> deleteUserById(const oatpp::String& id);

};

#endif //EXAMPLE_POSTGRESQL_USERSERVICE_HPP