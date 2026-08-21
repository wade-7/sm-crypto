// 演示程序：SM3 分步测试
// 当前阶段：验证 sm3_block_to_words（标准 5.3.1/5.3.2 分组拆字）
#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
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

    std::cout << "\n" << (failures == 0 ? "全部通过 ✔" : "有失败 ✘") << std::endl;
    return failures == 0 ? 0 : 1;
}
