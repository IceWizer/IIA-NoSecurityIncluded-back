
#include "userService.hpp"
#include <fstream>
#include <chrono>

oatpp::Object<UserDto> UserService::createUser(const oatpp::Object<CreateUserDto>& dto) {
  dto->password = PassHasher::make(dto->password);

  auto dbResult = m_database->createUser(dto);
  OATPP_ASSERT_HTTP(dbResult->isSuccess(), Status::CODE_500, dbResult->getErrorMessage());

  auto result = dbResult->fetch<oatpp::Vector<oatpp::Object<UserDto>>>();
  OATPP_ASSERT_HTTP(result->size() == 1, Status::CODE_500, "Unknown error");
  return result[0];
}

oatpp::Object<LoggedInDto> UserService::login(const oatpp::Object<LoginDto>& dto) {
  // Remove allocted memory with the password
  {
    auto dbResult = m_database->getPasswordByUsername(dto->username);
    OATPP_ASSERT_HTTP(dbResult->isSuccess(), Status::CODE_401, "Invalid username or password");
  
    auto user = dbResult->fetch<oatpp::Vector<oatpp::Object<UserPasswordDto>>>();
    OATPP_ASSERT_HTTP(user->size() == 1, Status::CODE_401, "Invalid username or password");
  
    OATPP_ASSERT_HTTP(!PassHasher::match(*user[0].get(), dto->password), Status::CODE_401, "Invalid username or password");
  }

  auto result = LoggedInDto::createShared();

  auto dbResult = m_database->getUserByUsername(dto->username);
  OATPP_ASSERT_HTTP(dbResult->isSuccess(), Status::CODE_401, "Invalid username or password");

  auto user = dbResult->fetch<oatpp::Vector<oatpp::Object<UserDto>>>();
  OATPP_ASSERT_HTTP(user->size() == 1, Status::CODE_401, "Invalid username or password");

  // Read private key from file
  std::ifstream keyFile("keys/jwtRS512.key");
  std::string rs_private_key((std::istreambuf_iterator<char>(keyFile)),
                             std::istreambuf_iterator<char>());
  keyFile.close();

  auto token = jwt::create()
    .set_type("JWT")
    .set_issuer("auth0")
    .set_payload_claim("id", jwt::claim(std::to_string(user[0]->id.getValue(0))))
    .set_payload_claim("username", jwt::claim(user[0]->username.getValue("")))
    .set_payload_claim("exp", jwt::claim(std::chrono::system_clock::now() + std::chrono::seconds{604800}))
    .set_expires_in(std::chrono::seconds{604800})  // 1 week
    .sign(jwt::algorithm::rs512("", rs_private_key, "", ""));

  result->token = token;

  return result;
}