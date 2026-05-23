#include "user_service.h"

UserService::UserService() = default;

User UserService::registerUser(const Request& request) {
    db_.connect();

    const std::string username = request.username.empty() ? "demo_user" : request.username;
    const std::string password_hash = request.password_hash.empty() ? "123456_hash" : request.password_hash;

    const auto existing_user = db_.findUserByName(username);
    if (existing_user.has_value()) {
        return existing_user.value();
    }

    User user{0, username, password_hash};
    db_.createUser(user);

    const auto saved_user = db_.findUserByName(user.username);
    if (saved_user.has_value()) {
        return saved_user.value();
    }

    return user;
}

AuthResult UserService::loginUser(const Request& request) {
    db_.connect();
    redis_client_.connect();

    const std::string username = request.username.empty() ? "demo_user" : request.username;
    const std::string password_hash = request.password_hash.empty() ? "123456_hash" : request.password_hash;

    const auto user = db_.findUserByName(username);
    if (!user.has_value()) {
        return {false, "user not found", "", {0, "", ""}};
    }

    if (user->password_hash != password_hash) {
        return {false, "password mismatch", "", *user};
    }

    const std::string token = generateToken(*user);
    redis_client_.setSession(token, user->id);
    return {true, "login ok", token, *user};
}

std::optional<std::uint64_t> UserService::validateToken(const std::string& token) {
    redis_client_.connect();
    return redis_client_.getUserIdByToken(token);
}

ActionResult UserService::logout(const Request& request) {
    redis_client_.connect();
    if (request.token.empty()) {
        return {false, "token is empty"};
    }

    redis_client_.removeSession(request.token);
    return {true, "logout ok"};
}

std::string UserService::generateToken(const User& user) const {
    return "token_" + std::to_string(user.id) + "_" + user.username;
}
