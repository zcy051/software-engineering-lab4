#ifndef HOTEL_STORE_H_
#define HOTEL_STORE_H_

#include <string>
#include <vector>

#include "models.h"

namespace hotel {

class Store {
 public:
  Store();

  void LoadSeedData();

  std::vector<User>& users() { return users_; }
  std::vector<Hotel>& hotels() { return hotels_; }
  std::vector<RoomType>& room_types() { return room_types_; }
  std::vector<Inventory>& inventories() { return inventories_; }
  std::vector<Booking>& bookings() { return bookings_; }
  std::vector<OperationLog>& logs() { return logs_; }

  User* FindUserByName(const std::string& name);
  User* FindUserById(int id);
  Hotel* FindHotelById(int id);
  RoomType* FindRoomTypeById(int id);
  Booking* FindBookingById(const std::string& id);
  Inventory* FindInventory(int room_type_id, int date);
  std::vector<Inventory*> FindInventoriesByRoomType(int room_type_id);

  int NextUserId();
  int NextHotelId();
  int NextRoomTypeId();
  int NextInventoryId();
  int NextLogId();
  std::string NextBookingId();

 private:
  std::vector<User> users_;
  std::vector<Hotel> hotels_;
  std::vector<RoomType> room_types_;
  std::vector<Inventory> inventories_;
  std::vector<Booking> bookings_;
  std::vector<OperationLog> logs_;

  int next_user_id_ = 1;
  int next_hotel_id_ = 1;
  int next_room_type_id_ = 1;
  int next_inventory_id_ = 1;
  int next_log_id_ = 1;
  int next_booking_seq_ = 1;
};

}  // namespace hotel

#endif  // HOTEL_STORE_H_
