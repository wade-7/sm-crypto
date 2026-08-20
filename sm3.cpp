// SM3 实现（GB/T 32905-2016）
//
// 目前还是空的。等你做完第 1 步 rotl 之后，
// 第 2 步（消息填充 sm3_pad）就在这里实现，标准看 4.2 节。

#include "sm3.h"
#include<vector>

//初始IV(8个字ABCDEFG);
static const uint32_t SM3_IV[8] = {
    0x7380166f, 0x4914b2b9, 0x172442d7, 0xda8a0600,
    0xa96f30bc, 0x163138aa, 0xe38dee4d, 0xb0fb0e4e
};

//常量Tj,分为前16后48;
uint32_t Tj(int j) { return j <= 15 ? 0x79cc4519 : 0x7a879d8a; }

//循环左移n位，对字操作
inline std :: uint32_t rotl(std :: uint32_t x,int n){
    return x << n | x >> (32 - n); 
}


std :: uint32_t FF(int j, uint32_t x, uint32_t y, uint32_t z){
    if(z >= 0 && z <= 15){
        return x ^ y ^ z;
    }
    else if(z >= 16 && z <=63){
        return (x & y) | (x & z) | (y & z); 
    }
}

std :: uint32_t GG(int j, uint32_t x, uint32_t y, uint32_t z){
    if(z >= 0 && z <= 15){
        return x ^ y ^ z;
    }
    else if(z >= 16 && z <=63){
        return (x & y) | (~x & z); 
    }
}

std :: uint32_t P0(const uint32_t x){
    return x ^ (rotl(x,9)) ^ (rotl(x,17));
}

std :: uint32_t P1(const uint32_t x){
    return x ^ (rotl(x,15)) ^ (rotl(x,23));
}

std :: vector<uint8_t> pad(const std :: vector<uint8_t>& msg){
    uint64_t bitlen = (uint64_t)msg.size() * 8;         //size.()返回字节数;
    std :: vector<uint8_t> out = msg;
    out.push_back(0x80);
    while (out.size() % 64 != 56){
        out.push_back(0x0);
    }
    for(int i = 7;i >= 0;i--){
        out.push_back((uint8_t)bitlen >> (8 * i));
    }
}
