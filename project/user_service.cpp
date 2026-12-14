#include "user_service.h"

#include <string>

namespace hotel {

UserService::UserService(Store* store, Logger* logger)
    : store_(store), logger_(logger) {}

User* UserService::Login(const std::string& username,
                         const std::string& password) {
  User* user = store_->FindUserByName(username);
  if (user == nullptr) return nullptr;
  if (user->password != password) return nullptr;
  return user;
}

bool UserService::Register(const std::string& username,
                           const std::string& password,
                           const std::string& phone, Role role,
                           int hotel_id, std::string* error) {
  if (username.empty() || password.empty()) {
    *error = "用户名或密码不能为空";
    return false;
  }
  if (store_->FindUserByName(username) != nullptr) {
    *error = "用户名已存在";
    return false;
  }
  if (role == Role::kHotelStaff) {
    if (store_->FindHotelById(hotel_id) == nullptr) {
      *error = "工作人员必须关联有效酒店";
      return false;
    }
  }
  User user;
  user.id = store_->NextUserId();
  user.username = username;
  user.password = password;
  user.phone = phone;
  user.role = role;
  user.hotel_id = (role == Role::kHotelStaff) ? hotel_id : -1;
  store_->users().push_back(user);
  logger_->Log(username, "注册", RoleToString(role), true);
  return true;
}

bool UserService::HasPermission(const User& user,
                                const std::string& action) const {
  if (user.role == Role::kPlatformAdmin) return true;
  if (user.role == Role::kHotelStaff) {
    if (action == "manage_hotel" || action == "audit" ||
        action == "view_statistics" || action == "view_logs") {
      return false;
    }
    return true;
  }
  if (user.role == Role::kCustomer) {
    return action == "search" || action == "booking";
  }
  return false;
}

}  // namespace hotel
