// sm-crypto —— SM3 演示程序
// 展示 sm3::sm3_hex 的用法，并用国标附录 A 测试向量验证算法正确性。
#include <iostream>
#include <string>

#include "sm3/sm3.h"

int main() {
    std::cout << "==== SM3 演示 ====\n\n";

    // 演示：计算 "abc" 的哈希
    std::cout << "sm3_hex(\"abc\") = " << sm3::sm3_hex("abc") << "\n\n";

    // 国标附录 A 测试向量验证
    std::string abcd16;
    for (int i = 0; i < 16; ++i) abcd16 += "abcd";   // 恰好 64 字节 = 一个分组

    struct Vector {
        const char* name;
        const std::string& input;
        const char* expect;
    };
    const Vector vectors[] = {
        {"A.1 abc", std::string("abc"),
         "66c7f0f462eeedd9d1f2d46bdc10e4e24167c4875cf2f7a2297da02b8f4ba8e0"},
        {"A.2 空串", std::string(""),
         "1ab21d8355cfa17f8e61194831e81a8f22bec8c728fefb747ed035eb5082aa2b"},
        {"A.3 abcd×16", abcd16,
         "debe9ff92275b8a138604889c18e5a4d6fdb70e5387e5765293dcba39c0c5732"},
    };

    int failures = 0;
    for (const auto& v : vectors) {
        std::string got = sm3::sm3_hex(v.input);
        bool ok = (got == v.expect);
        std::cout << (ok ? "[PASS] " : "[FAIL] ") << v.name << "\n";
        if (!ok) {
            std::cout << "  got    = " << got << "\n"
                      << "  expect = " << v.expect << "\n";
            ++failures;
        }
    }

    std::cout << "\n" << (failures == 0 ? "全部通过 ✔" : "有失败 ✘") << std::endl;
    return failures == 0 ? 0 : 1;
}
