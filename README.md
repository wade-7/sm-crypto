# sm-crypto

基于 C++17 的国密算法库，当前实现 **SM3 杂凑算法**（GB/T 32905-2016），提供命令行工具、国标测试，以及可选的 Qt 图形界面。后续计划扩展 SM4 / SM2。

## 已实现

- ✅ **SM3 杂凑算法**（GB/T 32905-2016）：消息填充、消息扩展、64 轮压缩函数
- ✅ **命令行工具** `sm3_demo`：标准输入 → SM3 杂凑
- ✅ **国标测试** `sm3_test`：附录 A 三个测试向量，全部通过
- ✅ **Qt 图形界面**（可选）：文本输入 / 文件选择 → SM3 哈希

## 依赖

| 用途 | 依赖 |
|---|---|
| 算法库 / 命令行 / 测试 | CMake 3.16+、C++17 编译器 |
| Qt 图形界面（可选） | Qt 6（仅当 `BUILD_GUI=ON` 时需要） |

算法库本身**零外部依赖**，纯 C++ 实现。

## 构建与使用

```bash
# 1. 构建（默认不编 GUI，无需 Qt）
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

# 2. 命令行工具：输出 "abc" 的 SM3 杂凑
echo "abc" | ./build/sm3_demo
# → 66c7f0f462eeedd9d1f2d46bdc10e4e24167c4875cf2f7a2297da02b8f4ba8e0

# 3. 运行国标测试
./build/sm3_test
```

### 构建 Qt 图形界面（可选）

需要先安装 [Qt 6](https://www.qt.io/download-open-source)：

```bash
cmake -S . -B build -DBUILD_GUI=ON
cmake --build build
# 运行 ./build/gui/SM_GUI/SM_GUI.exe
```

## 在你的项目里使用 SM3 库

```cpp
#include "sm3/sm3.h"

// 方式 1：字符串 → 十六进制哈希（方便展示）
std::string hex = sm3::sm3_hex("hello");
// → a4f7e6d8a3e9d8b2c1f4...

// 方式 2：字节数组 → 32 字节摘要（适合程序内部）
std::uint8_t data[] = {0x01, 0x02, 0xff};
std::uint8_t digest[32];
sm3::sm3_hash(data, sizeof(data), digest);
```

## 项目结构

```
sm-crypto/
├── sm3/            # SM3 算法库（核心）
│   ├── sm3.h       # 公共 API
│   └── sm3.cpp     # 实现
├── gui/SM_GUI/     # Qt 图形界面（可选）
├── main.cpp        # 命令行工具
├── test_sm3.cpp    # 国标测试
└── CMakeLists.txt  # 构建脚本
```

## 许可证

本项目采用双许可证发布，使用时任选其一：

- [MIT](LICENSE-MIT)
- [Apache License 2.0](LICENSE-APACHE)
