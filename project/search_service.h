#ifndef HOTEL_SEARCH_SERVICE_H_
#define HOTEL_SEARCH_SERVICE_H_

#include <string>
#include <vector>

#include "models.h"
#include "store.h"

namespace hotel {

struct SearchResult {
  RoomType* room_type;
  Hotel* hotel;
  double min_price;
  int min_stock;
};

class SearchService {
 public:
  explicit SearchService(Store* store);

  std::vector<SearchResult> Search(const std::string& city,
                                   const std::string& keyword,
                                   int check_in, int check_out,
                                   int guest_count, double max_price);

 private:
  Store* store_;
};

}  // namespace hotel

#endif  // HOTEL_SEARCH_SERVICE_H_
