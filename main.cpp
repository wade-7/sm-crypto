// 演示程序：现在只用来验证两件事——
//   1. 构建环境 OK（能编译、能运行）
//   2. 你写的第一个函数 rotl 对不对
#include <iostream>

#include "sm3.h"

int main() {
    std::cout << "hello sm3!" << std::endl;

    // ===== 第1步做完后（rotl 实现好了），取消下面两行注释，重新编译运行 =====
    // 期望看到：rotl(0x12345678, 4) = 23456781
    // std::cout << "rotl(0x12345678, 4) = " << std::hex << rotl(0x12345678u, 4) << std::endl;

    return 0;
}
