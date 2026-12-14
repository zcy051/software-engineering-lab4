#ifndef HOTEL_DEFECTS_H_
#define HOTEL_DEFECTS_H_

namespace hotel {

// 以下函数用于实验四的缺陷演示：刻意植入若干类型缺陷，
// 供静态分析、动态分析与模糊测试工具检测。正常业务不调用它们。

// 缺陷类型：内存泄漏（Memory Leak）
void DefectMemoryLeak();

// 缺陷类型：重复释放（Double Free）
void DefectDoubleFree();

// 缺陷类型：空指针解引用（NULL Pointer Dereference）
int DefectNullDeref(int* ptr);

// 缺陷类型：缓冲区溢出（Buffer Overflow），供模糊测试使用
void DefectBufferOverflow(const char* input);

}  // namespace hotel

#endif  // HOTEL_DEFECTS_H_
