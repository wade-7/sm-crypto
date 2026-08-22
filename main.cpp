// sm-crypto —— SM3 演示程序
// 从标准输入逐行读取文本，每行输出其 SM3 杂凑（64 位十六进制）。
// 用法示例：
//   sm3_demo                交互模式：输入一行，回车输出 hash；Ctrl+Z 结束
//   echo "abc" | sm3_demo   管道输入：输出 "abc" 的 hash
#include <iostream>
#include <string>

#include "sm3/sm3.h"

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        std::cout << "input : " << line << std::endl;
        std::cout << "hash : "<<sm3::sm3_hex(line) << "\n\n";
    }
    return 0;
}
