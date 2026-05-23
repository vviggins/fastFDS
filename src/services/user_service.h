#pragma once

#include "../models/action_result.h"
#include "../models/auth_result.h"
#include "../http/request.h"
#include "../models/user.h"
#include "../storage/db/db.h"
#include "../storage/redis/redis_client.h"

class UserService {
public:
    UserService();

    User registerUser(const Request& request);
    AuthResult loginUser(const Request& request);
    std::optional<std::uint64_t> validateToken(const std::string& token);
    ActionResult logout(const Request& request);

private:
    std::string generateToken(const User& user) const;

    Database db_;
    RedisClient redis_client_;
};
