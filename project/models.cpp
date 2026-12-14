#include "models.h"

#include <cstring>
#include <ctime>
#include <sstream>
#include <string>

namespace hotel {

std::string RoleToString(Role role) {
  switch (role) {
    case Role::kCustomer: return "顾客";
    case Role::kHotelStaff: return "酒店工作人员";
    case Role::kPlatformAdmin: return "平台管理员";
  }
  return "未知";
}

bool ParseRole(const std::string& text, Role* role) {
  if (text == "1") {
    *role = Role::kCustomer;
    return true;
  }
  if (text == "2") {
    *role = Role::kHotelStaff;
    return true;
  }
  if (text == "3") {
    *role = Role::kPlatformAdmin;
    return true;
  }
  return false;
}

std::string BookingStatusToString(BookingStatus status) {
  switch (status) {
    case BookingStatus::kPending: return "待确认";
    case BookingStatus::kConfirmed: return "已确认";
    case BookingStatus::kCheckedIn: return "已入住";
    case BookingStatus::kCheckedOut: return "已退房";
    case BookingStatus::kCancelled: return "已取消";
  }
  return "未知";
}

bool IsAllowedTransition(BookingStatus from, BookingStatus to) {
  switch (from) {
    case BookingStatus::kPending:
      return to == BookingStatus::kConfirmed ||
             to == BookingStatus::kCancelled;
    case BookingStatus::kConfirmed:
      return to == BookingStatus::kCheckedIn ||
             to == BookingStatus::kCancelled;
    case BookingStatus::kCheckedIn:
      return to == BookingStatus::kCheckedOut;
    case BookingStatus::kCheckedOut:
    case BookingStatus::kCancelled:
      return false;
  }
  return false;
}

static bool IsLeapYear(int year) {
  return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static int DaysInMonth(int year, int month) {
  static const int kDays[] = {0,   31,  28,  31,  30,  31,  30,
                              31,  31,  30,  31,  30,  31};
  if (month == 2 && IsLeapYear(year)) return 29;
  return kDays[month];
}

bool IsValidDate(int date) {
  int year = date / 10000;
  int month = (date / 100) % 100;
  int day = date % 100;
  if (year < 2000 || year > 2100) return false;
  if (month < 1 || month > 12) return false;
  if (day < 1 || day > DaysInMonth(year, month)) return false;
  return true;
}

int NextDay(int date) {
  int year = date / 10000;
  int month = (date / 100) % 100;
  int day = date % 100;
  day++;
  if (day > DaysInMonth(year, month)) {
    day = 1;
    month++;
    if (month > 12) {
      month = 1;
      year++;
    }
  }
  return year * 10000 + month * 100 + day;
}

int DaysBetween(int begin, int end) {
  int count = 0;
  int cur = begin;
  while (cur < end) {
    cur = NextDay(cur);
    count++;
    if (count > 3660) break;
  }
  return count;
}

std::string DateToString(int date) {
  std::ostringstream oss;
  oss << date / 10000 << "-" << ((date / 100) % 100) << "-" << (date % 100);
  return oss.str();
}

int ParseDate(const std::string& text) {
  int year = 0;
  int month = 0;
  int day = 0;
  if (text.size() == 10 && text[4] == '-' && text[7] == '-') {
    year = std::stoi(text.substr(0, 4));
    month = std::stoi(text.substr(5, 2));
    day = std::stoi(text.substr(8, 2));
  } else if (text.size() == 8) {
    year = std::stoi(text.substr(0, 4));
    month = std::stoi(text.substr(4, 2));
    day = std::stoi(text.substr(6, 2));
  } else {
    return 0;
  }
  return year * 10000 + month * 100 + day;
}

std::string NowString() {
  std::time_t now = std::time(nullptr);
  std::tm* tm_now = std::localtime(&now);
  char buf[32];
  std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_now);
  return std::string(buf);
}

}  // namespace hotel
