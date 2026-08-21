// sm-crypto —— 国密 SM3 杂凑算法（GB/T 32905-2016）
//
// 头文件只暴露公共 API，算法实现细节见 sm3/sm3.cpp。
// 用法示例：
//   std::uint8_t digest[32];
//   sm3::sm3_hash(data, len, digest);            // 输出 32 字节摘要
//   std::string hex = sm3::sm3_hex("abc");       // 输出 64 位十六进制

#ifndef SM3_H
#define SM3_H

#include <cstddef>
#include <cstdint>
#include <string>

namespace sm3 {

// SM3 杂凑：输入 data[0..len)，输出 32 字节摘要到 out
void sm3_hash(const std::uint8_t* data, std::size_t len, std::uint8_t out[32]);

// 便捷函数：输入字符串，返回 64 位十六进制摘要（小写）
std::string sm3_hex(const std::string& data);

}  // namespace sm3

#endif  // SM3_H
