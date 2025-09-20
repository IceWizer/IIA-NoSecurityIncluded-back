#ifndef USERCLIENT_HPP
#define USERCLIENT_HPP

#include "oatpp/orm/SchemaMigration.hpp"
#include "oatpp/orm/DbClient.hpp"
#include "oatpp/macro/codegen.hpp"

#include "dto/CreateUserDto.hpp"
#include "dto/UserDto.h"

#include OATPP_CODEGEN_BEGIN(DbClient) ///< Begin code-gen section

class UserClient : public oatpp::orm::DbClient {
public:

  UserClient(const std::shared_ptr<oatpp::orm::Executor>& executor)
    : oatpp::orm::DbClient(executor)
  {
  }

  QUERY(createUser,
        "INSERT INTO users (username, password, role) VALUES (:user.username, :user.password, :user.role) RETURNING *;",
        PARAM(oatpp::Object<CreateUserDto>, user));

  QUERY(getUserByUsername,
        "SELECT * FROM users WHERE username = :username;",
        PARAM(oatpp::String, username));

  QUERY(getUserByUuid,
        "SELECT * FROM users WHERE uuid = :uuid;",
        PARAM(oatpp::String, uuid));
};

#include OATPP_CODEGEN_END(DbClient) ///< End code-gen section

#endif // USERCLIENT_HPP