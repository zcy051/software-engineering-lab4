#include "booking_service.h"

#include <string>
#include <vector>

namespace hotel {

BookingService::BookingService(Store* store, HotelService* hotel_service,
                               Logger* logger)
    : store_(store), hotel_service_(hotel_service), logger_(logger) {}

int BookingService::CalcRooms(int room_type_id, int guest_count) {
  RoomType* room = store_->FindRoomTypeById(room_type_id);
  if (room == nullptr || room->max_occupancy < 1) return 1;
  return (guest_count + room->max_occupancy - 1) / room->max_occupancy;
}

bool BookingService::CheckAvailability(int room_type_id, int check_in,
                                       int check_out, int rooms,
                                       std::string* error) {
  int day = check_in;
  while (day < check_out) {
    Inventory* inv = store_->FindInventory(room_type_id, day);
    if (inv == nullptr) {
      *error = "所选日期无库存记录：" + DateToString(day);
      return false;
    }
    if (inv->closed) {
      *error = "该日期房型停售：" + DateToString(day);
      return false;
    }
    if (inv->stock < rooms) {
      *error = "库存不足：" + DateToString(day) + " 仅剩 " +
               std::to_string(inv->stock) + " 间";
      return false;
    }
    day = NextDay(day);
  }
  return true;
}

bool BookingService::ApplyStockChange(int room_type_id, int check_in,
                                      int check_out, int delta) {
  int day = check_in;
  while (day < check_out) {
    Inventory* inv = store_->FindInventory(room_type_id, day);
    if (inv == nullptr) return false;
    inv->stock += delta;
    day = NextDay(day);
  }
  return true;
}

bool BookingService::HasOverlapBooking(int customer_id, int room_type_id,
                                       int check_in, int check_out) {
  for (size_t i = 0; i < store_->bookings().size(); ++i) {
    const Booking& booking = store_->bookings()[i];
    if (booking.customer_id != customer_id) continue;
    if (booking.room_type_id != room_type_id) continue;
    if (booking.status == BookingStatus::kCancelled ||
        booking.status == BookingStatus::kCheckedOut) {
      continue;
    }
    if (check_in < booking.check_out && booking.check_in < check_out) {
      return true;
    }
  }
  return false;
}

bool BookingService::CreateBooking(User* customer, int room_type_id,
                                   int check_in, int check_out,
                                   int guest_count, std::string* booking_id,
                                   std::string* error) {
  if (!IsValidDate(check_in) || !IsValidDate(check_out)) {
    *error = "日期格式非法";
    return false;
  }
  if (check_in >= check_out) {
    *error = "退房日期必须晚于入住日期";
    return false;
  }
  RoomType* room = store_->FindRoomTypeById(room_type_id);
  if (room == nullptr) {
    *error = "房型不存在";
    return false;
  }
  if (!hotel_service_->IsHotelBookable(room->hotel_id)) {
    *error = "酒店临时停业，暂不可预订";
    return false;
  }
  if (guest_count < 1) {
    *error = "入住人数非法";
    return false;
  }
  int rooms = CalcRooms(room_type_id, guest_count);
  if (HasOverlapBooking(customer->id, room_type_id, check_in, check_out)) {
    *error = "你在该日期已有重叠预订，请勿重复提交";
    return false;
  }
  if (!CheckAvailability(room_type_id, check_in, check_out, rooms, error)) {
    return false;
  }
  ApplyStockChange(room_type_id, check_in, check_out, -rooms);
  Booking booking;
  booking.id = store_->NextBookingId();
  booking.customer_id = customer->id;
  booking.hotel_id = room->hotel_id;
  booking.room_type_id = room_type_id;
  booking.check_in = check_in;
  booking.check_out = check_out;
  booking.guest_count = guest_count;
  booking.status = BookingStatus::kPending;
  booking.created_at = NowString();
  store_->bookings().push_back(booking);
  *booking_id = booking.id;
  logger_->Log(customer->username, "提交预订", booking.id, true);
  return true;
}

bool BookingService::ConfirmBooking(const User& staff,
                                    const std::string& booking_id,
                                    std::string* error) {
  Booking* booking = store_->FindBookingById(booking_id);
  if (booking == nullptr) {
    *error = "预订不存在";
    return false;
  }
  if (staff.role == Role::kHotelStaff &&
      booking->hotel_id != staff.hotel_id) {
    *error = "只能操作本酒店的预订";
    return false;
  }
  if (!IsAllowedTransition(booking->status, BookingStatus::kConfirmed)) {
    *error = "当前状态不可确认";
    return false;
  }
  booking->status = BookingStatus::kConfirmed;
  logger_->Log(staff.username, "确认预订", booking_id, true);
  return true;
}

bool BookingService::ModifyBooking(const User& customer,
                                   const std::string& booking_id,
                                   int new_check_in, int new_check_out,
                                   std::string* error) {
  Booking* booking = store_->FindBookingById(booking_id);
  if (booking == nullptr) {
    *error = "预订不存在";
    return false;
  }
  if (booking->customer_id != customer.id) {
    *error = "只能修改本人预订";
    return false;
  }
  if (booking->status != BookingStatus::kPending &&
      booking->status != BookingStatus::kConfirmed) {
    *error = "当前状态不可修改";
    return false;
  }
  if (!IsValidDate(new_check_in) || !IsValidDate(new_check_out) ||
      new_check_in >= new_check_out) {
    *error = "日期非法";
    return false;
  }
  int rooms = CalcRooms(booking->room_type_id, booking->guest_count);
  ApplyStockChange(booking->room_type_id, booking->check_in,
                   booking->check_out, rooms);
  std::string avail_error;
  if (!CheckAvailability(booking->room_type_id, new_check_in, new_check_out,
                         rooms, &avail_error)) {
    ApplyStockChange(booking->room_type_id, booking->check_in,
                     booking->check_out, -rooms);
    *error = avail_error;
    return false;
  }
  ApplyStockChange(booking->room_type_id, new_check_in, new_check_out,
                   -rooms);
  booking->check_in = new_check_in;
  booking->check_out = new_check_out;
  logger_->Log(customer.username, "修改预订", booking_id, true);
  return true;
}

bool BookingService::CancelBooking(const User& user,
                                   const std::string& booking_id,
                                   std::string* error) {
  Booking* booking = store_->FindBookingById(booking_id);
  if (booking == nullptr) {
    *error = "预订不存在";
    return false;
  }
  if (user.role == Role::kCustomer && booking->customer_id != user.id) {
    *error = "只能取消本人预订";
    return false;
  }
  if (!IsAllowedTransition(booking->status, BookingStatus::kCancelled)) {
    *error = "当前状态不可取消";
    return false;
  }
  int rooms = CalcRooms(booking->room_type_id, booking->guest_count);
  ApplyStockChange(booking->room_type_id, booking->check_in,
                   booking->check_out, rooms);
  booking->status = BookingStatus::kCancelled;
  logger_->Log(user.username, "取消预订", booking_id, true);
  return true;
}

bool BookingService::CheckIn(const User& staff,
                             const std::string& booking_id,
                             std::string* error) {
  Booking* booking = store_->FindBookingById(booking_id);
  if (booking == nullptr) {
    *error = "预订不存在";
    return false;
  }
  if (staff.role == Role::kHotelStaff &&
      booking->hotel_id != staff.hotel_id) {
    *error = "只能操作本酒店的预订";
    return false;
  }
  if (!IsAllowedTransition(booking->status, BookingStatus::kCheckedIn)) {
    *error = "仅已确认的预订可办理入住";
    return false;
  }
  booking->status = BookingStatus::kCheckedIn;
  logger_->Log(staff.username, "办理入住", booking_id, true);
  return true;
}

bool BookingService::CheckOut(const User& staff,
                              const std::string& booking_id,
                              std::string* error) {
  Booking* booking = store_->FindBookingById(booking_id);
  if (booking == nullptr) {
    *error = "预订不存在";
    return false;
  }
  if (staff.role == Role::kHotelStaff &&
      booking->hotel_id != staff.hotel_id) {
    *error = "只能操作本酒店的预订";
    return false;
  }
  if (!IsAllowedTransition(booking->status, BookingStatus::kCheckedOut)) {
    *error = "仅已入住的预订可办理退房";
    return false;
  }
  booking->status = BookingStatus::kCheckedOut;
  logger_->Log(staff.username, "办理退房", booking_id, true);
  return true;
}

std::vector<Booking*> BookingService::ListByCustomer(int customer_id) {
  std::vector<Booking*> result;
  for (size_t i = 0; i < store_->bookings().size(); ++i) {
    if (store_->bookings()[i].customer_id == customer_id) {
      result.push_back(&store_->bookings()[i]);
    }
  }
  return result;
}

std::vector<Booking*> BookingService::ListByHotel(int hotel_id) {
  std::vector<Booking*> result;
  for (size_t i = 0; i < store_->bookings().size(); ++i) {
    if (store_->bookings()[i].hotel_id == hotel_id) {
      result.push_back(&store_->bookings()[i]);
    }
  }
  return result;
}

}  // namespace hotel
