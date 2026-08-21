// sm-crypto —— SM3 测试
// 用国标 GB/T 32905-2016 附录 A 的测试向量验证 sm3::sm3_hex。
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

#include "sm3/sm3.h"

int main() {
#ifdef _WIN32
    // 让控制台按 UTF-8 显示，避免中文乱码（Windows 默认代码页是 GBK）
    SetConsoleOutputCP(CP_UTF8);
#endif

    // "abcd" × 16 = 64 字节，恰好一个分组（附录 A.3）
    const char abcd16[] =
        "abcdabcdabcdabcdabcdabcdabcdabcd"
        "abcdabcdabcdabcdabcdabcdabcdabcd";

    // 输入全用 const char*，避免引用成员绑定临时对象的悬垂引用问题
    struct Vector {
        const char* name;
        const char* input;
        const char* expect;
    };
    const Vector vectors[] = {
        {"A.1 abc", "abc",
         "66c7f0f462eeedd9d1f2d46bdc10e4e24167c4875cf2f7a2297da02b8f4ba8e0"},
        {"A.2 空串", "",
         "1ab21d8355cfa17f8e61194831e81a8f22bec8c728fefb747ed035eb5082aa2b"},
        {"A.3 abcd×16", abcd16,
         "debe9ff92275b8a138604889c18e5a4d6fdb70e5387e5765293dcba39c0c5732"},
    };

    int failures = 0;
    for (const auto& v : vectors) {
        const std::string got = sm3::sm3_hex(v.input);
        const bool ok = (got == v.expect);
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
