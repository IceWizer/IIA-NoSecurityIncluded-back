#ifndef UserController_hpp
#define UserController_hpp

#include "dto/CreateUserDto.hpp"
#include "dto/PasswordTooWeak.hpp"

#include "service/userService.hpp"

#include "utils/entropyCheck.h"

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/web/mime/ContentMappers.hpp"
#include "oatpp/macro/codegen.hpp"
#include "oatpp/macro/component.hpp"
#include "oatpp/web/protocol/http/incoming/Request.hpp"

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

    ADD_CORS(createUser, 
        "http://localhost:5173", 
        "POST, GET, OPTIONS, PUT, DELETE",
        "DNT, User-Agent, X-Requested-With, If-Modified-Since, Cache-Control, Content-Type, Range, Authorization"
    );
    ENDPOINT("POST", "api/users", createUser,
        BODY_DTO(Object<CreateUserDto>, userDto)
    ) {
        if (!EntropyCheck::check(userDto->password)) {
            return createDtoResponse(Status::CODE_400, PasswordTooWeak::createShared());
        }

        return createDtoResponse(Status::CODE_200, m_userService.createUser(userDto));
    };

    ADD_CORS(login);
    ENDPOINT("POST", "api/auth", login,
        BODY_DTO(Object<LoginDto>, loginDto))
    {
        return createDtoResponse(Status::CODE_200, m_userService.login(loginDto));
    };
};

#include OATPP_CODEGEN_END(ApiController) //<- End Codegen

#endif /* UserController_hpp */
