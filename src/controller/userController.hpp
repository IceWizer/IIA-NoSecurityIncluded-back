#ifndef UserController_hpp
#define UserController_hpp

#include "dto/CreateUserDto.hpp"
#include "dto/PasswordTooWeak.hpp"

#include "service/userService.hpp"

#include "utils/entropyCheck.h"

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/web/mime/ContentMappers.hpp"
#include "oatpp/macro/codegen.hpp"

#include <string>
#include <sstream>
#include <iomanip>

#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

/**
 * User REST controller.
 */
class UserController : public oatpp::web::server::api::ApiController {
public:
    UserController(OATPP_COMPONENT(std::shared_ptr<oatpp::web::mime::ContentMappers>, apiContentMappers))
    : oatpp::web::server::api::ApiController(apiContentMappers)
            {}
private:
    UserService m_userService;
public:

    static std::shared_ptr<UserController> createShared(
            OATPP_COMPONENT(std::shared_ptr<oatpp::web::mime::ContentMappers>, apiContentMappers) // Inject ContentMappers
    ){
        return std::make_shared<UserController>(apiContentMappers);
    }

    ENDPOINT("POST", "users", createUser,
        BODY_DTO(Object<CreateUserDto>, userDto))
    {
        if (!EntropyCheck::check(userDto->password)) {
            return createDtoResponse(Status::CODE_400, PasswordTooWeak::createShared());
        }

        return createDtoResponse(Status::CODE_200, m_userService.createUser(userDto));
    };

    ENDPOINT("POST", "users/login", login,
        BODY_DTO(Object<LoginDto>, loginDto))
    {
        return createDtoResponse(Status::CODE_200, m_userService.login(loginDto));
    };
};

#include OATPP_CODEGEN_END(ApiController) //<- End Codegen

#endif /* UserController_hpp */
