#include "search_service.h"

#include <string>
#include <vector>

namespace hotel {

SearchService::SearchService(Store* store) : store_(store) {}

std::vector<SearchResult> SearchService::Search(
    const std::string& city, const std::string& keyword, int check_in,
    int check_out, int guest_count, double max_price) {
  std::vector<SearchResult> results;
  if (check_in >= check_out) return results;
  for (size_t i = 0; i < store_->room_types().size(); ++i) {
    RoomType& room = store_->room_types()[i];
    Hotel* hotel = store_->FindHotelById(room.hotel_id);
    if (hotel == nullptr || hotel->suspended) continue;
    if (!city.empty() && hotel->city != city) continue;
    if (!keyword.empty() &&
        hotel->name.find(keyword) == std::string::npos &&
        room.name.find(keyword) == std::string::npos) {
      continue;
    }
    if (guest_count > 0 && room.max_occupancy < guest_count) continue;
    int min_stock = -1;
    double min_price = -1.0;
    bool ok = true;
    int day = check_in;
    while (day < check_out) {
      Inventory* inv = store_->FindInventory(room.id, day);
      if (inv == nullptr || inv->closed) {
        ok = false;
        break;
      }
      if (min_stock < 0 || inv->stock < min_stock) min_stock = inv->stock;
      if (min_price < 0 || inv->price < min_price) min_price = inv->price;
      day = NextDay(day);
    }
    if (!ok) continue;
    if (min_stock <= 0) continue;
    if (max_price > 0 && min_price > max_price) continue;
    SearchResult item;
    item.room_type = &room;
    item.hotel = hotel;
    item.min_price = min_price;
    item.min_stock = min_stock;
    results.push_back(item);
  }
  return results;
}

}  // namespace hotel
