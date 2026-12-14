#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <string>
#include <vector>

#include "booking_service.h"
#include "hotel_service.h"
#include "logger.h"
#include "models.h"
#include "search_service.h"
#include "statistics_service.h"
#include "store.h"
#include "user_service.h"

using hotel::Booking;
using hotel::BookingService;
using hotel::BookingStatus;
using hotel::BookingStatusToString;
using hotel::DateToString;
using hotel::HotelService;
using hotel::IsValidDate;
using hotel::Logger;
using hotel::ParseDate;
using hotel::ParseRole;
using hotel::Role;
using hotel::RoleToString;
using hotel::SearchResult;
using hotel::SearchService;
using hotel::StatisticsService;
using hotel::Store;
using hotel::User;
using hotel::UserService;

int ReadInt(const std::string& prompt) {
  std::string line;
  while (true) {
    std::cout << prompt;
    if (!std::getline(std::cin, line)) return 0;
    try {
      return std::stoi(line);
    } catch (...) {
      std::cout << "输入无效，请输入整数。" << std::endl;
    }
  }
}

double ReadDouble(const std::string& prompt) {
  std::string line;
  while (true) {
    std::cout << prompt;
    if (!std::getline(std::cin, line)) return 0;
    try {
      return std::stod(line);
    } catch (...) {
      std::cout << "输入无效，请输入数字。" << std::endl;
    }
  }
}

std::string ReadLine(const std::string& prompt) {
  std::cout << prompt;
  std::string line;
  std::getline(std::cin, line);
  return line;
}

int ReadDate(const std::string& prompt) {
  while (true) {
    std::string line = ReadLine(prompt);
    int date = ParseDate(line);
    if (IsValidDate(date)) return date;
    std::cout << "日期无效，请使用 YYYY-MM-DD 格式。" << std::endl;
  }
}

void PrintSearchResults(const std::vector<SearchResult>& results) {
  if (results.empty()) {
    std::cout << "  未找到符合条件的房型。" << std::endl;
    return;
  }
  for (size_t i = 0; i < results.size(); ++i) {
    const SearchResult& r = results[i];
    std::cout << "  房型ID " << r.room_type->id << " | " << r.hotel->name
              << " | " << r.room_type->name << " | 可住 "
              << r.room_type->max_occupancy << " 人 | ¥" << r.min_price
              << " | 剩余 " << r.min_stock << " 间" << std::endl;
  }
}

void CustomerMenu(User* user, SearchService* search,
                  BookingService* booking) {
  while (true) {
    std::cout << "\n==== 顾客菜单 ====" << std::endl;
    std::cout << "1. 查询酒店" << std::endl;
    std::cout << "2. 预订房间" << std::endl;
    std::cout << "3. 我的订单" << std::endl;
    std::cout << "4. 修改预订" << std::endl;
    std::cout << "5. 取消预订" << std::endl;
    std::cout << "0. 退出登录" << std::endl;
    int choice = ReadInt("请选择：");
    if (choice == 0) break;
    if (choice == 1) {
      std::string city = ReadLine("城市（可空）：");
      std::string keyword = ReadLine("酒店名称关键词（可空）：");
      int check_in = ReadDate("入住日期 YYYY-MM-DD：");
      int check_out = ReadDate("退房日期 YYYY-MM-DD：");
      int guests = ReadInt("入住人数：");
      double max_price = ReadDouble("最高价格（0 表示不限）：");
      std::vector<SearchResult> results =
          search->Search(city, keyword, check_in, check_out, guests,
                         max_price);
      PrintSearchResults(results);
    } else if (choice == 2) {
      int room_type_id = ReadInt("房型ID：");
      int check_in = ReadDate("入住日期 YYYY-MM-DD：");
      int check_out = ReadDate("退房日期 YYYY-MM-DD：");
      int guests = ReadInt("入住人数：");
      std::string booking_id;
      std::string error;
      if (booking->CreateBooking(user, room_type_id, check_in, check_out,
                                 guests, &booking_id, &error)) {
        std::cout << "预订成功，订单号：" << booking_id << std::endl;
      } else {
        std::cout << "预订失败：" << error << std::endl;
      }
    } else if (choice == 3) {
      std::vector<Booking*> list = booking->ListByCustomer(user->id);
      if (list.empty()) {
        std::cout << "  暂无订单。" << std::endl;
      }
      for (size_t i = 0; i < list.size(); ++i) {
        Booking* b = list[i];
        std::cout << "  " << b->id << " | 房型" << b->room_type_id << " | "
                  << DateToString(b->check_in) << "~"
                  << DateToString(b->check_out) << " | "
                  << BookingStatusToString(b->status) << std::endl;
      }
    } else if (choice == 4) {
      std::string booking_id = ReadLine("订单号：");
      int check_in = ReadDate("新入住日期 YYYY-MM-DD：");
      int check_out = ReadDate("新退房日期 YYYY-MM-DD：");
      std::string error;
      if (booking->ModifyBooking(*user, booking_id, check_in, check_out,
                                 &error)) {
        std::cout << "修改成功。" << std::endl;
      } else {
        std::cout << "修改失败：" << error << std::endl;
      }
    } else if (choice == 5) {
      std::string booking_id = ReadLine("订单号：");
      std::string error;
      if (booking->CancelBooking(*user, booking_id, &error)) {
        std::cout << "取消成功。" << std::endl;
      } else {
        std::cout << "取消失败：" << error << std::endl;
      }
    }
  }
}

void StaffMenu(User* user, HotelService* hotel_service,
               BookingService* booking) {
  int hotel_id = user->hotel_id;
  while (true) {
    std::cout << "\n==== 工作人员菜单 ====" << std::endl;
    std::cout << "1. 房型管理" << std::endl;
    std::cout << "2. 库存与价格管理" << std::endl;
    std::cout << "3. 订单管理" << std::endl;
    std::cout << "0. 退出登录" << std::endl;
    int choice = ReadInt("请选择：");
    if (choice == 0) break;
    if (choice == 1) {
      std::vector<hotel::RoomType*> rooms =
          hotel_service->ListRoomTypesByHotel(hotel_id);
      std::cout << "本酒店房型：" << std::endl;
      for (size_t i = 0; i < rooms.size(); ++i) {
        std::cout << "  ID " << rooms[i]->id << " " << rooms[i]->name
                  << "（可住 " << rooms[i]->max_occupancy << " 人）"
                  << std::endl;
      }
      std::string add = ReadLine("是否新增房型？(y/n)：");
      if (add == "y") {
        std::string name = ReadLine("房型名称：");
        std::string bed = ReadLine("床型：");
        int occ = ReadInt("最大可住人数：");
        std::string fac = ReadLine("设施：");
        int new_id =
            hotel_service->AddRoomType(hotel_id, name, bed, occ, fac);
        std::cout << "新增房型 ID：" << new_id << std::endl;
      }
    } else if (choice == 2) {
      std::vector<hotel::RoomType*> rooms =
          hotel_service->ListRoomTypesByHotel(hotel_id);
      for (size_t i = 0; i < rooms.size(); ++i) {
        std::cout << "  ID " << rooms[i]->id << " " << rooms[i]->name
                  << std::endl;
      }
      int room_type_id = ReadInt("选择房型ID：");
      std::vector<hotel::Inventory*> invs =
          hotel_service->ListInventory(room_type_id);
      for (size_t i = 0; i < invs.size(); ++i) {
        std::cout << "  " << DateToString(invs[i]->date) << " 库存 "
                  << invs[i]->stock << " 价格 " << invs[i]->price
                  << (invs[i]->closed ? " [停售]" : "") << std::endl;
      }
      int date = ReadDate("设置哪一天 YYYY-MM-DD：");
      int stock = ReadInt("库存：");
      double price = ReadDouble("价格：");
      std::string closed = ReadLine("是否停售？(y/n)：");
      if (hotel_service->SetInventory(room_type_id, date, stock, price,
                                      closed == "y")) {
        std::cout << "设置成功。" << std::endl;
      } else {
        std::cout << "设置失败：参数非法。" << std::endl;
      }
    } else if (choice == 3) {
      std::vector<Booking*> list = booking->ListByHotel(hotel_id);
      std::cout << "本酒店订单：" << std::endl;
      for (size_t i = 0; i < list.size(); ++i) {
        std::cout << "  " << list[i]->id << " | "
                  << BookingStatusToString(list[i]->status) << std::endl;
      }
      std::string booking_id = ReadLine("订单号（直接回车跳过）：");
      if (!booking_id.empty()) {
        std::cout << "1. 确认 2. 办理入住 3. 办理退房" << std::endl;
        int action = ReadInt("操作：");
        std::string error;
        bool ok = false;
        if (action == 1) {
          ok = booking->ConfirmBooking(*user, booking_id, &error);
        } else if (action == 2) {
          ok = booking->CheckIn(*user, booking_id, &error);
        } else if (action == 3) {
          ok = booking->CheckOut(*user, booking_id, &error);
        }
        std::cout << (ok ? std::string("操作成功。")
                         : "操作失败：" + error) << std::endl;
      }
    }
  }
}

void AdminMenu(User* user, HotelService* hotel_service,
               StatisticsService* stats, Logger* logger) {
  (void)user;
  while (true) {
    std::cout << "\n==== 管理员菜单 ====" << std::endl;
    std::cout << "1. 酒店管理" << std::endl;
    std::cout << "2. 停售停业审核" << std::endl;
    std::cout << "3. 统计报表" << std::endl;
    std::cout << "4. 操作日志" << std::endl;
    std::cout << "0. 退出登录" << std::endl;
    int choice = ReadInt("请选择：");
    if (choice == 0) break;
    if (choice == 1) {
      std::vector<hotel::Hotel*> hotels = hotel_service->ListHotels();
      for (size_t i = 0; i < hotels.size(); ++i) {
        std::cout << "  ID " << hotels[i]->id << " " << hotels[i]->name
                  << " " << hotels[i]->city << " " << hotels[i]->star
                  << "星" << (hotels[i]->suspended ? " [停业]" : "")
                  << std::endl;
      }
      std::string add = ReadLine("是否新增酒店？(y/n)：");
      if (add == "y") {
        std::string name = ReadLine("名称：");
        std::string city = ReadLine("城市：");
        std::string addr = ReadLine("地址：");
        int star = ReadInt("星级：");
        int new_id = hotel_service->AddHotel(name, city, addr, star);
        std::cout << "新增酒店 ID：" << new_id << std::endl;
      }
    } else if (choice == 2) {
      std::vector<hotel::Hotel*> hotels = hotel_service->ListHotels();
      for (size_t i = 0; i < hotels.size(); ++i) {
        std::cout << "  ID " << hotels[i]->id << " " << hotels[i]->name
                  << (hotels[i]->suspended ? " [停业]" : "") << std::endl;
      }
      int hotel_id = ReadInt("酒店ID：");
      std::string act = ReadLine("停业还是开售？(stop/open)：");
      hotel_service->SetHotelSuspended(hotel_id, act == "stop");
      std::cout << "操作完成。" << std::endl;
    } else if (choice == 3) {
      int hotel_id = ReadInt("酒店ID：");
      int begin = ReadDate("开始日期 YYYY-MM-DD：");
      int end = ReadDate("结束日期 YYYY-MM-DD：");
      std::cout << "预订量：" << stats->CountBookingsByHotel(hotel_id)
                << std::endl;
      std::cout << "可售房间数：" << stats->TotalRooms(hotel_id, begin, end)
                << std::endl;
      std::cout << "入住率："
                << (stats->OccupancyRate(hotel_id, begin, end) * 100.0)
                << "%" << std::endl;
    } else if (choice == 4) {
      logger->PrintAll();
    }
  }
}

int main() {
#ifdef _WIN32
  // 将 Windows 控制台切换为 UTF-8，避免中文乱码。
  SetConsoleOutputCP(65001);
  SetConsoleCP(65001);
#endif
  Store store;
  store.LoadSeedData();
  Logger logger(&store);
  UserService user_service(&store, &logger);
  HotelService hotel_service(&store, &logger);
  BookingService booking_service(&store, &hotel_service, &logger);
  SearchService search_service(&store);
  StatisticsService stats_service(&store);

  std::cout << "酒店预订系统已启动。" << std::endl;
  std::cout << "测试账号：admin/admin123，staff1/staff123，"
            << "customer1/cust123" << std::endl;

  while (true) {
    std::cout << "\n========== 酒店预订系统 ==========" << std::endl;
    std::cout << "1. 登录" << std::endl;
    std::cout << "2. 注册" << std::endl;
    std::cout << "0. 退出" << std::endl;
    int choice = ReadInt("请选择：");
    if (choice == 0) break;
    if (choice == 1) {
      std::string name = ReadLine("用户名：");
      std::string password = ReadLine("密码：");
      User* user = user_service.Login(name, password);
      if (user == nullptr) {
        std::cout << "登录失败：用户名或密码错误。" << std::endl;
        continue;
      }
      std::cout << "欢迎，" << user->username << "（"
                << RoleToString(user->role) << "）" << std::endl;
      if (user->role == Role::kCustomer) {
        CustomerMenu(user, &search_service, &booking_service);
      } else if (user->role == Role::kHotelStaff) {
        StaffMenu(user, &hotel_service, &booking_service);
      } else {
        AdminMenu(user, &hotel_service, &stats_service, &logger);
      }
    } else if (choice == 2) {
      std::string name = ReadLine("用户名：");
      std::string password = ReadLine("密码：");
      std::string phone = ReadLine("手机号：");
      int r = ReadInt("角色（1 顾客 / 2 工作人员 / 3 管理员）：");
      Role role;
      if (!ParseRole(std::to_string(r), &role)) {
        std::cout << "角色无效。" << std::endl;
        continue;
      }
      int hotel_id = -1;
      if (role == Role::kHotelStaff) {
        hotel_id = ReadInt("所属酒店ID：");
      }
      std::string error;
      if (user_service.Register(name, password, phone, role, hotel_id,
                                &error)) {
        std::cout << "注册成功，请登录。" << std::endl;
      } else {
        std::cout << "注册失败：" << error << std::endl;
      }
    }
  }
  std::cout << "感谢使用，再见。" << std::endl;
  return 0;
}
