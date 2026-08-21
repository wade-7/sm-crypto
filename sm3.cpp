// SM3 实现（GB/T 32905-2016）
//
// ── 命名规范（与头文件路线图一致）──
//   算法主步骤统一用 sm3_ 前缀（snake_case）：
//     sm3_pad      消息填充（标准 5.2 节）
//     sm3_expand   消息扩展（标准 5.3.2 节）
//     sm3_compress 压缩函数（标准 5.3.3 节）
//     sm3_hash     主流程（标准 5.3.1 节）
//   内部轮工具函数保留国标短名，仅本文件内部使用：
//     rotl（国标 <<< 运算）、Tj（4.2 常量）、
//     FF/GG（4.3 布尔函数）、P0/P1（4.4 置换函数）
//
// ── 已实现 ──
//   rotl、Tj、FF/GG、P0/P1              内部轮工具函数（国标第 4 章）
//   sm3_pad             消息填充（标准 5.2 节）
//   sm3_block_to_words  分组拆字（标准 5.3.1/5.3.2 节：64 字节分组 → 16 个字）
//
// ── 未完成（待实现，按顺序）──
//   1. sm3_expand    消息扩展（标准 5.3.2 节）
//   2. sm3_compress  压缩函数（标准 5.3.3 节）
//   3. sm3_hash      主流程组装（标准 5.3.1 节，头文件已声明）

#include "sm3.h"
#include <vector>
#include <array>
namespace sm3 {

// ── SM3 常量 ──
constexpr std::size_t SM3_BLOCK_BYTES    = 64;   // 一个分组 = 512 位 = 64 字节
constexpr std::size_t SM3_WORD_BYTES     = 4;    // 一个字 32 位 = 4 字节
constexpr std::size_t SM3_LEN_FIELD_BYTES = 8;   // 长度字段 64 位 = 8 字节
constexpr std::size_t SM3_PAD_TARGET     = SM3_BLOCK_BYTES - SM3_LEN_FIELD_BYTES; // 56
constexpr std::size_t SM3_PRE_SIZE       = 16;   // 一个分组拆分字数
constexpr std::size_t SM3_EXPAND_SIZE_1  = 68;   // 第一类拓展
constexpr std::size_t SM3_EXPAND_SIZE_2  = 64;   // 第二类拓展

// 初始向量 IV（标准 4.1 初始值）：8 个 32 位字
const std::uint32_t SM3_IV[8] = {
    0x7380166f, 0x4914b2b9, 0x172442d7, 0xda8a0600,
    0xa96f30bc, 0x163138aa, 0xe38dee4d, 0xb0fb0e4e
};

// 轮常数 Tj（标准 4.2 常量）：前 16 轮用 0x79cc4519，后 48 轮用 0x7a879d8a
std::uint32_t Tj(int j) { return j <= 15 ? 0x79cc4519 : 0x7a879d8a; }

// 32 位字循环左移 n 位
std::uint32_t rotl(std::uint32_t x,int n){
    return (x << n)| (x >> (32 - n)); 
}

// 轮布尔函数 FF_j（标准 4.3 布尔函数）：前 16 轮异或，后 48 轮多数函数
std::uint32_t FF(int j, std::uint32_t x, std::uint32_t y, std::uint32_t z){
    if (j >= 0 && j <= 15)
        return x ^ y ^ z;
    else
        return (x & y) | (x & z) | (y & z); 
}

// 轮布尔函数 GG_j（标准 4.3 布尔函数）：前 16 轮异或，后 48 轮 (x&y)|(~x&z)
std::uint32_t GG(int j, std::uint32_t x, std::uint32_t y, std::uint32_t z){
    if (j >= 0 && j <= 15)
        return x ^ y ^ z;
    else 
        return (x & y) | (~x & z); 
}

// 置换 P0（标准 4.4 置换函数）：压缩函数内使用
std::uint32_t P0(const std::uint32_t x){
    return x ^ (rotl(x,9)) ^ (rotl(x,17));
}

// 置换 P1（标准 4.4 置换函数）：消息扩展内使用
std::uint32_t P1(const std::uint32_t x){
    return x ^ (rotl(x,15)) ^ (rotl(x,23));
}

// 消息填充（标准 5.2 节）：补 0x80 → 补零至 56 mod 64 → 追加 64 位大端比特长度
std::vector<std::uint8_t> sm3_pad(const std::vector<std::uint8_t>& msg) {
    std::uint64_t bitlen = static_cast<std::uint64_t>(msg.size()) * 8;   // 原始消息的比特长度（字节数 × 8）
    std::vector<std::uint8_t> out = msg;
    out.push_back(0x80);                                // 1. 末尾补 1 个 1 比特
    while (out.size() % SM3_BLOCK_BYTES != SM3_PAD_TARGET) {                     // 2. 补零，为长度字段留出最后 8 字节
        out.push_back(0x00);
    }
    for (int i = 7; i >= 0; --i) {                      // 3. 64 位比特长度按大端序（高字节在前）
        out.push_back(static_cast<std::uint8_t>(bitlen >> (8 * i)));
    }
    return out;
}

// 分组拆字（标准 5.3.1/5.3.2 节）：把填充后消息的第 i 个分组（64 字节）按大端拆成 16 个字
std::array<std::uint32_t, SM3_PRE_SIZE> sm3_block_to_words(const std::vector<std::uint8_t>& out, std::size_t i) {
    const std::uint8_t* begin = out.data() + i * SM3_BLOCK_BYTES;
    //定义分组W0,W1...W15;
    std::array<std::uint32_t, 16> w{};
    //对于组逐个分配每个字；通过每个字节移位或运算合成字；
    for (std::size_t k = 0; k < 16; ++k) {
        w[k] = (static_cast<std::uint32_t>(begin[4 * k])     << 24)
             | (static_cast<std::uint32_t>(begin[4 * k + 1]) << 16)
             | (static_cast<std::uint32_t>(begin[4 * k + 2]) << 8)
             |  static_cast<std::uint32_t>(begin[4 * k + 3]);
    }
    return w;
}

// 第一类扩展（标准 5.3.2 节第二步）：由 w[j-16]..w[j-6] 生成 w[j]，j = 16..67
std::uint32_t sm3_expand_1_fun(const std::array<std::uint32_t, SM3_EXPAND_SIZE_1>& w, std::size_t j) {
    return P1(w[j - 16] ^ w[j - 9] ^ rotl(w[j - 3], 15))
         ^ rotl(w[j - 13], 7)
         ^ w[j - 6];
}

// 消息扩展（标准 5.3.2 节）：输入 16 个字，输出 68 个字 w[0..67]
std::array<std::uint32_t, SM3_EXPAND_SIZE_1> sm3_expand_1(
    const std::array<std::uint32_t, SM3_PRE_SIZE>& w) {
    std::array<std::uint32_t, SM3_EXPAND_SIZE_1> w_expand_1{};
    for (std::size_t j = 0; j < SM3_PRE_SIZE; ++j) {
        w_expand_1[j] = w[j];                 // W0..W15 原样复制
    }
    for (std::size_t j = SM3_PRE_SIZE; j < SM3_EXPAND_SIZE_1; ++j) {
        w_expand_1[j] = sm3_expand_1_fun(w_expand_1, j);   // 生成 W16..W67
    }
    return w_expand_1;
}

// 第二类扩展（标准 5.3.2 节第步）：由 w[j0]..w[67] 生成 wp[j]，j = 0..63
std::uint32_t SM3_expand_2_fun(const std::array<std::uint32_t,SM3_EXPAND_SIZE_1> w_expand_1,std::size_t j){

    return w_expand_1[j] ^ w_expand_1[j + 4];
}

// 消息扩展（标准 5.3.2 节）：输入 68 个字，输出 64 个字 w[0..64]
std::array<std::uint32_t,SM3_EXPAND_SIZE_2> SM3_expand_2(
    const std::array<std::uint32_t,SM3_EXPAND_SIZE_1>& w_expand_1){
        std::array<std::uint32_t, SM3_EXPAND_SIZE_2> w_expand_2{};
        for(std::size_t j = 0; j < 64; j++){
            w_expand_2[j] = SM3_expand_2_fun(w_expand_1,j);
        }
        return w_expand_2;
    }

}  // namespace sm3