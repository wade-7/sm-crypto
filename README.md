# sm-crypto

基于 C++ 实现的国密算法库（SM2 / SM3 / SM4），目标是提供安全、易用、可移植的密码学组件。

## 功能特性

- SM2 椭圆曲线公钥密码算法（密钥生成 / 签名验签 / 加解密）
- SM3 密码杂凑算法
- SM4 分组密码算法（ECB / CBC / CTR 等工作模式）
- 纯 C++ 实现，无外部运行时依赖

## 构建

依赖 CMake 3.16+ 与支持 C++17 的编译器。

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## 测试

```bash
ctest --test-dir build --output-on-failure
```

## 许可证

本项目采用双许可证发布：

- [MIT](LICENSE-MIT)
- [Apache License 2.0](LICENSE-APACHE)

使用时任选其一即可。
