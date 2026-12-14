#ifndef HOTEL_HOTEL_SERVICE_H_
#define HOTEL_HOTEL_SERVICE_H_

#include <string>
#include <vector>

#include "logger.h"
#include "models.h"
#include "store.h"

namespace hotel {

class HotelService {
 public:
  HotelService(Store* store, Logger* logger);

  // 酒店管理（平台管理员）。
  std::vector<Hotel*> ListHotels();
  int AddHotel(const std::string& name, const std::string& city,
               const std::string& address, int star);
  bool UpdateHotel(int hotel_id, const std::string& name,
                   const std::string& city, const std::string& address,
                   int star);
  bool SetHotelSuspended(int hotel_id, bool suspended);
  bool IsHotelBookable(int hotel_id);

  // 房型管理（酒店工作人员）。
  std::vector<RoomType*> ListRoomTypesByHotel(int hotel_id);
  int AddRoomType(int hotel_id, const std::string& name,
                  const std::string& bed_type, int max_occupancy,
                  const std::string& facilities);
  bool UpdateRoomType(int room_type_id, const std::string& name,
                      const std::string& bed_type, int max_occupancy,
                      const std::string& facilities);

  // 库存与价格。
  std::vector<Inventory*> ListInventory(int room_type_id);
  bool SetInventory(int room_type_id, int date, int stock, double price,
                    bool closed);
  Inventory* GetInventory(int room_type_id, int date);
  bool DecreaseStock(int room_type_id, int date, int n);
  void IncreaseStock(int room_type_id, int date, int n);

 private:
  Store* store_;
  Logger* logger_;
};

}  // namespace hotel

#endif  // HOTEL_HOTEL_SERVICE_H_
