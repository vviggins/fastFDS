#pragma once

#include "../http/response.h"
#include "../http/request.h"
#include "../services/user_service.h"

class UserHandler {
public:
    Response registerUser(const Request& request);
    Response loginUser(const Request& request);
    Response logout(const Request& request);

private:
    UserService user_service_;
    Response buildResponse(const User& user) const;
    Response buildAuthResponse(const AuthResult& auth_result) const;
};
