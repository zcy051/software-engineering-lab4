#include "statistics_service.h"

namespace hotel {

StatisticsService::StatisticsService(Store* store) : store_(store) {}

int StatisticsService::CalcRooms(int room_type_id, int guest_count) {
  RoomType* room = store_->FindRoomTypeById(room_type_id);
  if (room == nullptr || room->max_occupancy < 1) return 1;
  return (guest_count + room->max_occupancy - 1) / room->max_occupancy;
}

int StatisticsService::CountBookingsByHotel(int hotel_id) {
  int count = 0;
  for (size_t i = 0; i < store_->bookings().size(); ++i) {
    const Booking& booking = store_->bookings()[i];
    if (booking.hotel_id == hotel_id &&
        booking.status != BookingStatus::kCancelled) {
      count++;
    }
  }
  return count;
}

int StatisticsService::TotalRooms(int hotel_id, int begin, int end) {
  int total = 0;
  for (size_t i = 0; i < store_->room_types().size(); ++i) {
    RoomType& room = store_->room_types()[i];
    if (room.hotel_id != hotel_id) continue;
    int day = begin;
    while (day < end) {
      Inventory* inv = store_->FindInventory(room.id, day);
      if (inv != nullptr) total += inv->stock;
      day = NextDay(day);
    }
  }
  return total;
}

int StatisticsService::BookedRooms(int hotel_id, int begin, int end) {
  int booked = 0;
  for (size_t i = 0; i < store_->bookings().size(); ++i) {
    Booking& booking = store_->bookings()[i];
    if (booking.hotel_id != hotel_id) continue;
    if (booking.status != BookingStatus::kCheckedIn &&
        booking.status != BookingStatus::kCheckedOut) {
      continue;
    }
    if (booking.check_in < end && booking.check_out > begin) {
      booked += CalcRooms(booking.room_type_id, booking.guest_count);
    }
  }
  return booked;
}

double StatisticsService::OccupancyRate(int hotel_id, int begin, int end) {
  int total = TotalRooms(hotel_id, begin, end);
  if (total == 0) return 0.0;
  int booked = BookedRooms(hotel_id, begin, end);
  return static_cast<double>(booked) / static_cast<double>(total);
}

}  // namespace hotel
