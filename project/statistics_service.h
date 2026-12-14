#ifndef HOTEL_STATISTICS_SERVICE_H_
#define HOTEL_STATISTICS_SERVICE_H_

#include "models.h"
#include "store.h"

namespace hotel {

class StatisticsService {
 public:
  explicit StatisticsService(Store* store);

  int CountBookingsByHotel(int hotel_id);
  int TotalRooms(int hotel_id, int begin, int end);
  int BookedRooms(int hotel_id, int begin, int end);
  double OccupancyRate(int hotel_id, int begin, int end);

 private:
  int CalcRooms(int room_type_id, int guest_count);
  Store* store_;
};

}  // namespace hotel

#endif  // HOTEL_STATISTICS_SERVICE_H_
