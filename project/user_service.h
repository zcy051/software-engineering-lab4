#ifndef HOTEL_USER_SERVICE_H_
#define HOTEL_USER_SERVICE_H_

#include <string>

#include "logger.h"
#include "models.h"
#include "store.h"

namespace hotel {

class UserService {
 public:
  UserService(Store* store, Logger* logger);

  // 登录成功返回用户指针，失败返回 nullptr。
  User* Login(const std::string& username, const std::string& password);

  // 注册新用户；失败时通过 error 返回原因。
  bool Register(const std::string& username, const std::string& password,
                const std::string& phone, Role role, int hotel_id,
                std::string* error);

  // 简单的角色-动作权限判断。
  bool HasPermission(const User& user, const std::string& action) const;

 private:
  Store* store_;
  Logger* logger_;
};

}  // namespace hotel

#endif  // HOTEL_USER_SERVICE_H_
