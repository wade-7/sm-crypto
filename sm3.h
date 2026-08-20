// sm-crypto —— 国密 SM3 杂凑算法（GB/T 32905-2016）
//
// 实现路线（按顺序，每步一个函数）：
//   第1步  rotl         循环左移        （就在下面，3 行）
//   第2步  sm3_pad      消息填充        （标准 4.2 节）
//   第3步  sm3_expand   消息扩展        （标准 4.3 节）
//   第4步  sm3_compress 压缩函数        （标准 4.4 节）
//   第5步  sm3_hash     主流程组装      （标准 4.5 节）
//   第6步  用标准附录 B 的测试向量验证

#ifndef SM3_H
#define SM3_H

#include <cstddef>
#include <cstdint>
#include <string>
#include<vector>
#include<cstring>

// ===== 第1步：循环左移（你今晚的第一个函数）=====
// 把 32 位无符号数 x 循环左移 n 位（0 <= n <= 31）。
// 例：rotl(0x12345678u, 4) 的结果应为 0x23456781u
// TODO(你)：取消下面注释，填上实现（就一行）：
// 提示：(x << n) | (x >> (32 - n))

// ===== 最终 API（先放着，暂时用不到）=====
// SM3 杂凑：输入 data[0..len)，输出 32 字节摘要到 out
void sm3_hash(const std::uint8_t* data, std::size_t len, std::uint8_t out[32]);

inline std::uint32_t rotl(std::uint32_t x, int n);

//FF分段函数
uint32_t FF(int j, uint32_t x, uint32_t y, uint32_t z);

// 便捷函数：输入字符串，返回 64 位十六进制摘要
std::string sm3_hex(const std::string& data);

#endif  // SM3_H
