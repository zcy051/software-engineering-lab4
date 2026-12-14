#include "defects.h"

#include <cstring>

namespace hotel {

// 修复 1：内存泄漏 —— 分配后正确释放。
void DefectMemoryLeak() {
  int* buffer = new int[100];
  buffer[0] = 42;
  delete[] buffer;
}

// 修复 2：双重释放 —— 释放后置空，避免再次释放。
void DefectDoubleFree() {
  int* p = new int(7);
  delete p;
  p = nullptr;
}

// 修复 3：空指针解引用 —— 解引用前先判空。
int DefectNullDeref(int* ptr) {
  if (ptr == nullptr) {
    return 0;
  }
  return *ptr;
}

// 修复 4：缓冲区溢出 —— 使用 strncpy 限制拷贝长度并手动补 '\0'。
void DefectBufferOverflow(const char* input) {
  char buf[16];
  if (input == nullptr) {
    return;
  }
  std::strncpy(buf, input, sizeof(buf) - 1);
  buf[sizeof(buf) - 1] = '\0';
}

}  // namespace hotel
