#ifndef HOTEL_LOGGER_H_
#define HOTEL_LOGGER_H_

#include <string>

#include "store.h"

namespace hotel {

class Logger {
 public:
  explicit Logger(Store* store);

  void Log(const std::string& operator_name, const std::string& type,
           const std::string& target, bool success);

  void PrintAll() const;
  void PrintFiltered(const std::string& type) const;

 private:
  Store* store_;
};

}  // namespace hotel

#endif  // HOTEL_LOGGER_H_
