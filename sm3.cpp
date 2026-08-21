// SM3 实现（GB/T 32905-2016）
//
// ── 命名规范（与头文件路线图一致）──
//   算法主步骤统一用 sm3_ 前缀（snake_case）：
//     sm3_pad        消息填充（标准 5.2 节）
//     sm3_expand_1/2 消息扩展（标准 5.3.2 节）
//     sm3_cf         压缩函数（标准 5.3.3 节）
//     sm3_hash       主流程（标准 5.3.1 节）
//   内部轮工具函数保留国标短名，仅本文件内部使用：
//     rotl（国标 <<< 运算）、Tj（4.2 常量）、
//     FF/GG（4.3 布尔函数）、P0/P1（4.4 置换函数）
//
// ── 已实现 ──
//   rotl、Tj、FF/GG、P0/P1              内部轮工具函数（国标第 4 章）
//   sm3_pad             消息填充（标准 5.2 节）
//   sm3_block_to_words  分组拆字（标准 5.3.1/5.3.2 节：64 字节分组 → 16 个字）
//   sm3_expand_1/2      消息扩展（标准 5.3.2 节：W[0..67]、W'[0..63]）
//   sm3_cf              压缩函数（标准 5.3.3 节：64 轮迭代）
//
// ── 未完成（待实现，按顺序）──
//   1. sm3_hash      主流程组装（标准 5.3.1 节，头文件已声明）

#include "sm3.h"
#include <vector>
#include <array>
namespace sm3 {

// ── SM3 常量 ──
constexpr std::size_t SM3_BLOCK_BYTES    = 64;   // 一个分组 = 512 位 = 64 字节
constexpr std::size_t SM3_WORD_BYTES     = 4;    // 一个字 32 位 = 4 字节
constexpr std::size_t SM3_LEN_FIELD_BYTES = 8;   // 长度字段 64 位 = 8 字节
constexpr std::size_t SM3_PAD_TARGET     = SM3_BLOCK_BYTES - SM3_LEN_FIELD_BYTES; // 56
constexpr std::size_t SM3_PRE_SIZE       = 16;   // 一个分组拆成 16 个字 W[0..15]
constexpr std::size_t SM3_EXPAND_SIZE_1  = 68;   // 第一类扩展：W[0..67] 共 68 字
constexpr std::size_t SM3_EXPAND_SIZE_2  = 64;   // 第二类扩展：W'[0..63] 共 64 字
constexpr std::size_t SM3_IV_SIZE        = 8;    // 状态 V / IV 的字数（8 个 32 位字）

// 初始向量 IV（标准 4.1 初始值）：8 个 32 位字
constexpr std::uint32_t SM3_IV[SM3_IV_SIZE] = {
    0x7380166f, 0x4914b2b9, 0x172442d7, 0xda8a0600,
    0xa96f30bc, 0x163138aa, 0xe38dee4d, 0xb0fb0e4e
};

// 轮常数 Tj（标准 4.2 常量）：前 16 轮用 0x79cc4519，后 48 轮用 0x7a879d8a
std::uint32_t Tj(int j) { return j <= 15 ? 0x79cc4519 : 0x7a879d8a; }

// 32 位字循环左移 n 位
std::uint32_t rotl(std::uint32_t x, int n) {
    if (n == 0) return x;
    return (x << n) | (x >> (32 - n)); 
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

// 分组拆字（标准 5.3.2 节第一步）：把填充后消息的第 i 个分组（64 字节）按大端拆成 16 个字 W[0..15]
std::array<std::uint32_t, SM3_PRE_SIZE> sm3_block_to_words(
    const std::vector<std::uint8_t>& out, std::size_t i) {
    const std::uint8_t* begin = out.data() + i * SM3_BLOCK_BYTES;
    std::array<std::uint32_t, SM3_PRE_SIZE> w{};
    for (std::size_t k = 0; k < SM3_PRE_SIZE; ++k) {
        w[k] = (static_cast<std::uint32_t>(begin[SM3_WORD_BYTES * k])     << 24)
             | (static_cast<std::uint32_t>(begin[SM3_WORD_BYTES * k + 1]) << 16)
             | (static_cast<std::uint32_t>(begin[SM3_WORD_BYTES * k + 2]) << 8)
             |  static_cast<std::uint32_t>(begin[SM3_WORD_BYTES * k + 3]);
    }
    return w;
}

// 第一类扩展（标准 5.3.2 节第二步）：由 w[j-16]..w[j-6] 生成 w[j]，j = 16..67
std::uint32_t sm3_expand_1_fun(const std::array<std::uint32_t, SM3_EXPAND_SIZE_1>& w,
    std::size_t j) {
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

// 第二类扩展（标准 5.3.2 节第三步）：W'[j] = W[j] ⊕ W[j+4]，j = 0..63
std::uint32_t sm3_expand_2_fun(const std::array<std::uint32_t, SM3_EXPAND_SIZE_1>& w_expand_1,
    std::size_t j) {
    return w_expand_1[j] ^ w_expand_1[j + 4];
}

// 第二类扩展（标准 5.3.2 节）：输入 W[0..67]，输出 W'[0..63]
std::array<std::uint32_t, SM3_EXPAND_SIZE_2> sm3_expand_2(
    const std::array<std::uint32_t, SM3_EXPAND_SIZE_1>& w_expand_1) {
    std::array<std::uint32_t, SM3_EXPAND_SIZE_2> w_expand_2{};
    for (std::size_t j = 0; j < SM3_EXPAND_SIZE_2; ++j) {
        w_expand_2[j] = sm3_expand_2_fun(w_expand_1, j);
    }
    return w_expand_2;
}

// 压缩函数 CF（标准 5.3.3 节）：对一个分组 B 做 64 轮迭代压缩，返回 V(i+1)
std::array<std::uint32_t, SM3_IV_SIZE> sm3_cf(
    std::array<std::uint32_t, SM3_IV_SIZE> v,
    const std::array<std::uint32_t, SM3_PRE_SIZE>& b) {
    // 消息扩展只做一次（标准 5.3.2）：W[0..67] 和 W'[0..63]
    const std::array<std::uint32_t, SM3_EXPAND_SIZE_1> w = sm3_expand_1(b);
    const std::array<std::uint32_t, SM3_EXPAND_SIZE_2> wp = sm3_expand_2(w);

    std::array<std::uint32_t, SM3_IV_SIZE> temp = v;   // 保存 V(i)，用于最后的异或

    //64轮混淆
    for (std::size_t j = 0; j < 64; ++j) {
        // 中间变量（标准 5.3.3）：SS1、SS2、TT1、TT2
        const std::uint32_t ss1 = rotl(rotl(v[0], 12) + v[4] + rotl(Tj(j), j % 32), 7);
        const std::uint32_t ss2 = ss1 ^ rotl(v[0], 12);
        const std::uint32_t tt1 = FF(j, v[0], v[1], v[2]) + v[3] + ss2 + wp[j];
        const std::uint32_t tt2 = GG(j, v[4], v[5], v[6]) + v[7] + ss1 + w[j];

        // 寄存器移位：D←C, C←B<<<9, B←A, A←TT1
        v[3] = v[2];
        v[2] = rotl(v[1], 9);
        v[1] = v[0];
        v[0] = tt1;
        // H←G, G←F<<<19, F←E, E←P0(TT2)
        v[7] = v[6];
        v[6] = rotl(v[5], 19);
        v[5] = v[4];
        v[4] = P0(tt2);
    }

    // V(i+1) = ABCDEFGH ⊕ V(i)，逐元素异或
    std::array<std::uint32_t, SM3_IV_SIZE> result{};
    for (std::size_t k = 0; k < SM3_IV_SIZE; ++k) {
        result[k] = v[k] ^ temp[k];
    }
    return result;
} 

//迭代至最后
std::array<std::uint32_t,SM3_IV_SIZE> sm3_compress(const std::vector<std::uint8_t> sm3_pad){
        std::array<std::uint32_t, SM3_PRE_SIZE> b_i;
        std::array<std::uint32_t, SM3_IV_SIZE> v{};
        for (std::size_t k = 0; k < SM3_IV_SIZE; ++k){
            v[k] = SM3_IV[k];
        } 
        std::size_t i = 0;
        while (i * SM3_BLOCK_BYTES < sm3_pad.size()){
           b_i = sm3_block_to_words(sm3_pad, i);
           v = sm3_cf(v, b_i);
           i ++;
        }
        return v;
    }

// SM3 杂凑（标准 5.3.1 主流程）：填充 → 逐分组压缩 → 8 字大端转 32 字节摘要
void sm3_hash(const std::uint8_t* data, std::size_t len, std::uint8_t out[32]) {
    const std::vector<std::uint8_t> msg(data, data + len);
    const std::vector<std::uint8_t> padded = sm3_pad(msg);
    const std::array<std::uint32_t, SM3_IV_SIZE> v = sm3_compress(padded);
    for (std::size_t k = 0; k < SM3_IV_SIZE; ++k) {          // 8 个字按大端拼成 32 字节
        out[4 * k]     = static_cast<std::uint8_t>(v[k] >> 24);
        out[4 * k + 1] = static_cast<std::uint8_t>(v[k] >> 16);
        out[4 * k + 2] = static_cast<std::uint8_t>(v[k] >> 8);
        out[4 * k + 3] = static_cast<std::uint8_t>(v[k]);
    }
}

// 便捷函数：输入字符串，返回 64 位小写十六进制摘要
std::string sm3_hex(const std::string& data) {
    std::uint8_t digest[32];
    sm3_hash(reinterpret_cast<const std::uint8_t*>(data.data()), data.size(), digest);
    static const char hex_digits[] = "0123456789abcdef";
    std::string out;
    out.reserve(64);
    for (int i = 0; i < 32; ++i) {
        out.push_back(hex_digits[digest[i] >> 4]);
        out.push_back(hex_digits[digest[i] & 0x0F]);
    }
    return out;
}


}  // namespace sm3