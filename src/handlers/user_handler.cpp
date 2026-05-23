#include "user_handler.h"

Response UserHandler::registerUser(const Request& request) {
    return buildResponse(user_service_.registerUser(request));
}

Response UserHandler::loginUser(const Request& request) {
    return buildAuthResponse(user_service_.loginUser(request));
}

Response UserHandler::logout(const Request& request) {
    const auto result = user_service_.logout(request);
    return {result.success ? 200 : 401, result.message};
}

Response UserHandler::buildResponse(const User& user) const {
    return {200, std::to_string(user.id) + ":" + user.username + ":" + user.password_hash};
}

Response UserHandler::buildAuthResponse(const AuthResult& auth_result) const {
    if (!auth_result.success) {
        return {401, auth_result.message};
    }

    return {
        200,
        std::to_string(auth_result.user.id) + ":" + auth_result.user.username + ":" + auth_result.token
    };
}
