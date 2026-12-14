#include "logger.h"

#include <iostream>
#include <string>

namespace hotel {

Logger::Logger(Store* store) : store_(store) {}

void Logger::Log(const std::string& operator_name, const std::string& type,
                 const std::string& target, bool success) {
  OperationLog log;
  log.id = store_->NextLogId();
  log.operator_name = operator_name;
  log.operation_type = type;
  log.target = target;
  log.time = NowString();
  log.success = success;
  store_->logs().push_back(log);
}

void Logger::PrintAll() const {
  std::cout << "---- 操作日志 ----" << std::endl;
  if (store_->logs().empty()) {
    std::cout << "  (暂无日志)" << std::endl;
  }
  for (size_t i = 0; i < store_->logs().size(); ++i) {
    const OperationLog& log = store_->logs()[i];
    std::cout << log.time << " | " << log.operator_name << " | "
              << log.operation_type << " | " << log.target << " | "
              << (log.success ? "成功" : "失败") << std::endl;
  }
}

void Logger::PrintFiltered(const std::string& type) const {
  std::cout << "---- 操作日志（筛选：" << type << "）----" << std::endl;
  bool found = false;
  for (size_t i = 0; i < store_->logs().size(); ++i) {
    const OperationLog& log = store_->logs()[i];
    if (log.operation_type.find(type) == std::string::npos) continue;
    found = true;
    std::cout << log.time << " | " << log.operator_name << " | "
              << log.operation_type << " | " << log.target << " | "
              << (log.success ? "成功" : "失败") << std::endl;
  }
  if (!found) std::cout << "  (无匹配日志)" << std::endl;
}

}  // namespace hotel
