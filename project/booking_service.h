#ifndef HOTEL_BOOKING_SERVICE_H_
#define HOTEL_BOOKING_SERVICE_H_

#include <string>
#include <vector>

#include "hotel_service.h"
#include "logger.h"
#include "models.h"
#include "store.h"

namespace hotel {

class BookingService {
 public:
  BookingService(Store* store, HotelService* hotel_service, Logger* logger);

  bool CreateBooking(User* customer, int room_type_id, int check_in,
                     int check_out, int guest_count, std::string* booking_id,
                     std::string* error);
  bool ConfirmBooking(const User& staff, const std::string& booking_id,
                      std::string* error);
  bool ModifyBooking(const User& customer, const std::string& booking_id,
                     int new_check_in, int new_check_out,
                     std::string* error);
  bool CancelBooking(const User& user, const std::string& booking_id,
                     std::string* error);
  bool CheckIn(const User& staff, const std::string& booking_id,
               std::string* error);
  bool CheckOut(const User& staff, const std::string& booking_id,
                std::string* error);

  std::vector<Booking*> ListByCustomer(int customer_id);
  std::vector<Booking*> ListByHotel(int hotel_id);

 private:
  bool CheckAvailability(int room_type_id, int check_in, int check_out,
                         int rooms, std::string* error);
  bool ApplyStockChange(int room_type_id, int check_in, int check_out,
                        int delta);
  bool HasOverlapBooking(int customer_id, int room_type_id, int check_in,
                         int check_out);
  int CalcRooms(int room_type_id, int guest_count);

  Store* store_;
  HotelService* hotel_service_;
  Logger* logger_;
};

}  // namespace hotel

#endif  // HOTEL_BOOKING_SERVICE_H_
