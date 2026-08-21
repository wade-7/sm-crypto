// sm-crypto —— 国密 SM3 杂凑算法（GB/T 32905-2016）
//
// 实现路线（按顺序，每步一个函数）：
//   第1步  rotl         循环左移        （就在下面，3 行）
//   第2步  sm3_pad      消息填充        （标准 5.2 节）
//   第3步  sm3_expand_1/2  消息扩展     （标准 5.3.2 节）
//   第4步  sm3_cf          压缩函数     （标准 5.3.3 节）
//   第5步  sm3_hash        主流程组装   （标准 5.3.1 节）
//   第6步  用标准附录 A 的测试向量验证

#ifndef SM3_H
#define SM3_H

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace sm3 {

// ===== 最终 API =====
// SM3 杂凑：输入 data[0..len)，输出 32 字节摘要到 out
void sm3_hash(const std::uint8_t* data, std::size_t len, std::uint8_t out[32]);

// 便捷函数：输入字符串，返回 64 位十六进制摘要
std::string sm3_hex(const std::string& data);

// ===== 内部工具（当前阶段暴露供 main 测试，最终移回 cpp）=====
// 分组拆字（标准 5.3.1/5.3.2）：把填充后消息的第 i 个分组（64 字节）按大端拆成 16 个字
std::array<std::uint32_t, 16> sm3_block_to_words(
    const std::vector<std::uint8_t>& out, std::size_t i);

}  // namespace sm3

#endif  // SM3_H
