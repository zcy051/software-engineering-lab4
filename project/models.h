#ifndef HOTEL_MODELS_H_
#define HOTEL_MODELS_H_

#include <string>

namespace hotel {

// 用户角色。
enum class Role {
  kCustomer = 0,
  kHotelStaff = 1,
  kPlatformAdmin = 2
};

std::string RoleToString(Role role);
bool ParseRole(const std::string& text, Role* role);

// 预订状态。
enum class BookingStatus {
  kPending = 0,
  kConfirmed = 1,
  kCheckedIn = 2,
  kCheckedOut = 3,
  kCancelled = 4
};

std::string BookingStatusToString(BookingStatus status);
bool IsAllowedTransition(BookingStatus from, BookingStatus to);

// 用户。
struct User {
  int id = 0;
  std::string username;
  std::string password;
  std::string phone;
  Role role = Role::kCustomer;
  int hotel_id = -1;
};

// 酒店。
struct Hotel {
  int id = 0;
  std::string name;
  std::string city;
  std::string address;
  int star = 3;
  bool suspended = false;
};

// 房型。
struct RoomType {
  int id = 0;
  int hotel_id = 0;
  std::string name;
  std::string bed_type;
  int max_occupancy = 1;
  std::string facilities;
};

// 每日库存与价格（房型 x 日期）。
struct Inventory {
  int id = 0;
  int room_type_id = 0;
  int date = 0;  // YYYYMMDD
  int stock = 0;
  double price = 0.0;
  bool closed = false;
};

// 预订记录。
struct Booking {
  std::string id;
  int customer_id = 0;
  int hotel_id = 0;
  int room_type_id = 0;
  int check_in = 0;   // YYYYMMDD
  int check_out = 0;  // YYYYMMDD
  int guest_count = 1;
  BookingStatus status = BookingStatus::kPending;
  std::string created_at;
};

// 操作日志。
struct OperationLog {
  int id = 0;
  std::string operator_name;
  std::string operation_type;
  std::string target;
  std::string time;
  bool success = true;
};

// 日期工具：日期用 YYYYMMDD 整数表示。
bool IsValidDate(int date);
int NextDay(int date);
int DaysBetween(int begin, int end);
std::string DateToString(int date);
int ParseDate(const std::string& text);

// 当前时间字符串。
std::string NowString();

}  // namespace hotel

#endif  // HOTEL_MODELS_H_
