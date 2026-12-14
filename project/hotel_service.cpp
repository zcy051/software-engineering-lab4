#include "hotel_service.h"

#include <string>
#include <vector>

namespace hotel {

HotelService::HotelService(Store* store, Logger* logger)
    : store_(store), logger_(logger) {}

std::vector<Hotel*> HotelService::ListHotels() {
  std::vector<Hotel*> result;
  for (size_t i = 0; i < store_->hotels().size(); ++i) {
    result.push_back(&store_->hotels()[i]);
  }
  return result;
}

int HotelService::AddHotel(const std::string& name, const std::string& city,
                           const std::string& address, int star) {
  if (name.empty() || city.empty()) return 0;
  if (star < 1 || star > 5) return 0;
  Hotel hotel;
  hotel.id = store_->NextHotelId();
  hotel.name = name;
  hotel.city = city;
  hotel.address = address;
  hotel.star = star;
  hotel.suspended = false;
  store_->hotels().push_back(hotel);
  logger_->Log("admin", "新增酒店", name, true);
  return hotel.id;
}

bool HotelService::UpdateHotel(int hotel_id, const std::string& name,
                               const std::string& city,
                               const std::string& address, int star) {
  Hotel* hotel = store_->FindHotelById(hotel_id);
  if (hotel == nullptr) return false;
  if (name.empty() || city.empty() || star < 1 || star > 5) return false;
  hotel->name = name;
  hotel->city = city;
  hotel->address = address;
  hotel->star = star;
  logger_->Log("admin", "修改酒店", name, true);
  return true;
}

bool HotelService::SetHotelSuspended(int hotel_id, bool suspended) {
  Hotel* hotel = store_->FindHotelById(hotel_id);
  if (hotel == nullptr) return false;
  hotel->suspended = suspended;
  logger_->Log("admin", suspended ? "酒店停业" : "酒店开售", hotel->name,
               true);
  return true;
}

bool HotelService::IsHotelBookable(int hotel_id) {
  Hotel* hotel = store_->FindHotelById(hotel_id);
  return hotel != nullptr && !hotel->suspended;
}

std::vector<RoomType*> HotelService::ListRoomTypesByHotel(int hotel_id) {
  std::vector<RoomType*> result;
  for (size_t i = 0; i < store_->room_types().size(); ++i) {
    if (store_->room_types()[i].hotel_id == hotel_id) {
      result.push_back(&store_->room_types()[i]);
    }
  }
  return result;
}

int HotelService::AddRoomType(int hotel_id, const std::string& name,
                              const std::string& bed_type, int max_occupancy,
                              const std::string& facilities) {
  if (store_->FindHotelById(hotel_id) == nullptr) return 0;
  if (name.empty() || max_occupancy < 1) return 0;
  RoomType room;
  room.id = store_->NextRoomTypeId();
  room.hotel_id = hotel_id;
  room.name = name;
  room.bed_type = bed_type;
  room.max_occupancy = max_occupancy;
  room.facilities = facilities;
  store_->room_types().push_back(room);
  logger_->Log("staff", "新增房型", name, true);
  return room.id;
}

bool HotelService::UpdateRoomType(int room_type_id, const std::string& name,
                                  const std::string& bed_type,
                                  int max_occupancy,
                                  const std::string& facilities) {
  RoomType* room = store_->FindRoomTypeById(room_type_id);
  if (room == nullptr) return false;
  if (name.empty() || max_occupancy < 1) return false;
  room->name = name;
  room->bed_type = bed_type;
  room->max_occupancy = max_occupancy;
  room->facilities = facilities;
  logger_->Log("staff", "修改房型", name, true);
  return true;
}

std::vector<Inventory*> HotelService::ListInventory(int room_type_id) {
  return store_->FindInventoriesByRoomType(room_type_id);
}

bool HotelService::SetInventory(int room_type_id, int date, int stock,
                                double price, bool closed) {
  if (!IsValidDate(date)) return false;
  if (stock < 0 || price <= 0) return false;
  if (store_->FindRoomTypeById(room_type_id) == nullptr) return false;
  Inventory* inv = store_->FindInventory(room_type_id, date);
  if (inv == nullptr) {
    Inventory record;
    record.id = store_->NextInventoryId();
    record.room_type_id = room_type_id;
    record.date = date;
    record.stock = stock;
    record.price = price;
    record.closed = closed;
    store_->inventories().push_back(record);
  } else {
    inv->stock = stock;
    inv->price = price;
    inv->closed = closed;
  }
  logger_->Log("staff", "设置库存", std::to_string(room_type_id) + "_" +
               DateToString(date), true);
  return true;
}

Inventory* HotelService::GetInventory(int room_type_id, int date) {
  return store_->FindInventory(room_type_id, date);
}

bool HotelService::DecreaseStock(int room_type_id, int date, int n) {
  Inventory* inv = store_->FindInventory(room_type_id, date);
  if (inv == nullptr) return false;
  if (inv->closed) return false;
  if (inv->stock < n) return false;
  inv->stock -= n;
  return true;
}

void HotelService::IncreaseStock(int room_type_id, int date, int n) {
  Inventory* inv = store_->FindInventory(room_type_id, date);
  if (inv == nullptr) return;
  inv->stock += n;
}

}  // namespace hotel
