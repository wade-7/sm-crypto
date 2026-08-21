// 演示程序：SM3 测试
// 1. 内部工具测试（拆字、大端序）
// 2. 国标附录 A 测试向量（算法正确性的及格线）
#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "sm3.h"

namespace {

int failures = 0;

void check(bool ok, const char* name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << "\n";
    if (!ok) ++failures;
}

}  // namespace

int main() {
    std::cout << "==== SM3 分步测试 ====\n\n";

    // 测试 1：64 字节全 0 块 → 16 个字全为 0
    {
        std::vector<std::uint8_t> block(64, 0x00);
        auto w = sm3::sm3_block_to_words(block, 0);
        bool ok = true;
        for (auto x : w) ok = ok && (x == 0u);
        check(ok, "block_to_words：全 0 块 → 全 0 字");
    }

    // 测试 2：大端序正确性
    // 块 = 00 01 02 03 04 ... 3F，第 i 个字应为 0x00010203 + i*0x04040404
    {
        std::vector<std::uint8_t> block(64);
        for (std::size_t k = 0; k < 64; ++k) block[k] = static_cast<std::uint8_t>(k);
        auto w = sm3::sm3_block_to_words(block, 0);
        bool ok = true;
        for (int i = 0; i < 16; ++i) {
            ok = ok && (w[i] == static_cast<std::uint32_t>(0x00010203u) + i * 0x04040404u);
        }
        check(ok, "block_to_words：大端序正确");

        // 打印前 2 个和最后 1 个字，方便肉眼核对
        std::cout << "  w[0]  = " << std::hex << std::setw(8) << std::setfill('0') << w[0]
                  << "\n  w[1]  = " << w[1]
                  << "\n  w[15] = " << w[15] << std::dec << std::endl;
    }

    // ===== 国标附录 A 测试向量（算法正确性验证）=====
    {
        // A.1：输入 "abc"
        check(sm3::sm3_hex("abc") ==
                  "66c7f0f462eeedd9d1f2d46bdc10e4e24167c4875cf2f7a2297da02b8f4ba8e0",
              "国标向量 A.1：abc");

        // A.2：输入空串
        check(sm3::sm3_hex("") ==
                  "1ab21d8355cfa17f8e61194831e81a8f22bec8c728fefb747ed035eb5082aa2b",
              "国标向量 A.2：空串");

        // A.3：输入 "abcd" × 16（恰好一个 512 位分组）
        std::string msg;
        for (int i = 0; i < 16; ++i) msg += "abcd";
        check(sm3::sm3_hex(msg) ==
                  "debe9ff92275b8a138604889c18e5a4d6fdb70e5387e5765293dcba39c0c5732",
              "国标向量 A.3：abcd×16");
    }

    std::cout << "\n" << (failures == 0 ? "全部通过 ✔" : "有失败 ✘") << std::endl;
    return failures == 0 ? 0 : 1;
}
