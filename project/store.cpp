#include "store.h"

#include <sstream>
#include <string>
#include <vector>

namespace hotel {

Store::Store() {}

void Store::LoadSeedData() {
  users_.push_back(User{NextUserId(), "admin", "admin123",
                        "13800000000", Role::kPlatformAdmin, -1});

  int h1 = NextHotelId();
  hotels_.push_back(Hotel{h1, "全季酒店·人民广场店", "上海",
                          "南京东路100号", 4, false});
  int h2 = NextHotelId();
  hotels_.push_back(Hotel{h2, "汉庭酒店·外滩店", "上海",
                          "金陵东路22号", 3, false});

  users_.push_back(User{NextUserId(), "staff1", "staff123",
                        "13800000001", Role::kHotelStaff, h1});
  users_.push_back(User{NextUserId(), "staff2", "staff123",
                        "13800000002", Role::kHotelStaff, h2});
  users_.push_back(User{NextUserId(), "customer1", "cust123",
                        "13800000003", Role::kCustomer, -1});

  int r1 = NextRoomTypeId();
  room_types_.push_back(RoomType{r1, h1, "大床房", "1.8m大床", 2,
                                 "WiFi/空调"});
  int r2 = NextRoomTypeId();
  room_types_.push_back(RoomType{r2, h1, "双床房", "两张1.2m床", 2,
                                 "WiFi/空调"});
  int r3 = NextRoomTypeId();
  room_types_.push_back(RoomType{r3, h2, "大床房", "1.8m大床", 2, "WiFi"});

  for (int day = 20261120; day <= 20261130; day = NextDay(day)) {
    inventories_.push_back(Inventory{NextInventoryId(), r1, day, 5, 358.0,
                                     false});
    inventories_.push_back(Inventory{NextInventoryId(), r2, day, 3, 398.0,
                                     false});
    inventories_.push_back(Inventory{NextInventoryId(), r3, day, 8, 266.0,
                                     false});
  }
}

User* Store::FindUserByName(const std::string& name) {
  for (size_t i = 0; i < users_.size(); ++i) {
    if (users_[i].username == name) return &users_[i];
  }
  return nullptr;
}

User* Store::FindUserById(int id) {
  for (size_t i = 0; i < users_.size(); ++i) {
    if (users_[i].id == id) return &users_[i];
  }
  return nullptr;
}

Hotel* Store::FindHotelById(int id) {
  for (size_t i = 0; i < hotels_.size(); ++i) {
    if (hotels_[i].id == id) return &hotels_[i];
  }
  return nullptr;
}

RoomType* Store::FindRoomTypeById(int id) {
  for (size_t i = 0; i < room_types_.size(); ++i) {
    if (room_types_[i].id == id) return &room_types_[i];
  }
  return nullptr;
}

Booking* Store::FindBookingById(const std::string& id) {
  for (size_t i = 0; i < bookings_.size(); ++i) {
    if (bookings_[i].id == id) return &bookings_[i];
  }
  return nullptr;
}

Inventory* Store::FindInventory(int room_type_id, int date) {
  for (size_t i = 0; i < inventories_.size(); ++i) {
    if (inventories_[i].room_type_id == room_type_id &&
        inventories_[i].date == date) {
      return &inventories_[i];
    }
  }
  return nullptr;
}

std::vector<Inventory*> Store::FindInventoriesByRoomType(int room_type_id) {
  std::vector<Inventory*> result;
  for (size_t i = 0; i < inventories_.size(); ++i) {
    if (inventories_[i].room_type_id == room_type_id) {
      result.push_back(&inventories_[i]);
    }
  }
  return result;
}

int Store::NextUserId() { return next_user_id_++; }

int Store::NextHotelId() { return next_hotel_id_++; }

int Store::NextRoomTypeId() { return next_room_type_id_++; }

int Store::NextInventoryId() { return next_inventory_id_++; }

int Store::NextLogId() { return next_log_id_++; }

std::string Store::NextBookingId() {
  std::ostringstream oss;
  oss << "BK" << (100000 + next_booking_seq_);
  next_booking_seq_++;
  return oss.str();
}

}  // namespace hotel
