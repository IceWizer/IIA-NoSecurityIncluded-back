#ifndef DashboardController_hpp
#define DashboardController_hpp

#include "dto/CreateUserDto.hpp"
#include "dto/PasswordTooWeak.hpp"

#include "service/userService.hpp"

#include "utils/entropyCheck.h"

#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/web/mime/ContentMappers.hpp"
#include "oatpp/macro/codegen.hpp"

#include "jwt-cpp/jwt.h"


#include <string>
#include <sstream>
#include <iomanip>
#include <fstream>

#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

/**
 * User REST controller.
 */
class DashboardController : public oatpp::web::server::api::ApiController {
public:
    DashboardController(OATPP_COMPONENT(std::shared_ptr<oatpp::web::mime::ContentMappers>, apiContentMappers))
    : oatpp::web::server::api::ApiController(apiContentMappers)
            {
                setDefaultAuthorizationHandler(std::make_shared<oatpp::web::server::handler::BearerAuthorizationHandler>("Authorization"));
            }
            
    static std::shared_ptr<DashboardController> createShared(
            OATPP_COMPONENT(std::shared_ptr<oatpp::web::mime::ContentMappers>, apiContentMappers) // Inject ContentMappers
    ){
        return std::make_shared<DashboardController>(apiContentMappers);
    }

    ENDPOINT_INFO(getDashboard) {
        info->summary = "Get Dashboard";
        info->description = "Retrieves the user dashboard after verifying JWT token authentication. This endpoint requires a valid Bearer token in the Authorization header.";
        info->addResponse<oatpp::String>(Status::CODE_200, "application/json", "Dashboard data");
        info->addResponse<oatpp::String>(Status::CODE_401, "application/json", "Unauthorized - Invalid or missing token");
        info->addResponse<oatpp::String>(Status::CODE_500, "application/json", "Internal server error");
        info->addSecurityRequirement("BearerAuth");
    }
    ADD_CORS(getDashboard);
    ENDPOINT("GET", "api/dashboard", getDashboard, 
        AUTHORIZATION(std::shared_ptr<oatpp::web::server::handler::DefaultBearerAuthorizationObject>, authObject))
    {
        // Get the token from the request
        // Read private key from file
        std::ifstream keyFile("keys/jwtRS512.key.pub");
        std::string rs_pub_key((std::istreambuf_iterator<char>(keyFile)),
                                std::istreambuf_iterator<char>());
        keyFile.close();

        auto verify = jwt::verify()
            // We only need an RSA public key to verify tokens
            .allow_algorithm(jwt::algorithm::rs512(rs_pub_key, "", "", ""))
            // We expect token to come from a known authorization server
            .with_issuer("auth0");

        verify.verify(jwt::decode(authObject->token));
        
        return createResponse(Status::CODE_200, "Dashboard");
    };
};

#include OATPP_CODEGEN_END(ApiController) //<- End Codegen

#endif /* DashboardController_hpp */
