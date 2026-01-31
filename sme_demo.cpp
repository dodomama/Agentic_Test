/**
 * M4 Mac - ARM SME (Scalable Matrix Extension) 简单示例
 * 检测 SME 支持并输出流式向量长度
 *
 * 编译 (需在 M4 Mac 上，Xcode 15+ / Clang 17+):
 *   clang++ -march=armv8-a+sme -o sme_demo sme_demo.cpp
 *
 * 运行:
 *   ./sme_demo
 */

#if defined(__aarch64__) && defined(__ARM_FEATURE_SME)
#include <arm_sme.h>
#endif
#include <iostream>

#if defined(__aarch64__) && defined(__ARM_FEATURE_SME)

// 流式模式下执行，获取 SME 向量长度
__attribute__((__arm_locally_streaming)) void print_sme_info() {
    // 获取流式 SVE 向量长度（32 位字数）
    // M4 上通常为 16，即 512 位
    uint32_t vl_w = svcntw();
    uint32_t vl_b = vl_w * 4;  // 字节数
    uint32_t vl_bits = vl_b * 8;

    std::cout << "SME 流式向量长度:" << std::endl;
    std::cout << "  - 32 位字: " << vl_w << std::endl;
    std::cout << "  - 字节: " << vl_b << std::endl;
    std::cout << "  - 位: " << vl_bits << std::endl;
    std::cout << "  - ZA 矩阵大小: " << (vl_b * vl_b) << " 字节" << std::endl;
}

int main() {
    std::cout << "=== M4 / ARM SME 检测 ===" << std::endl;

    if (__arm_has_sme()) {
        std::cout << "SME 支持: 是" << std::endl;
        print_sme_info();
        std::cout << "\n连接成功！你的 M4 已启用 SME 加速。" << std::endl;
    } else {
        std::cout << "SME 支持: 否" << std::endl;
        std::cout << "提示: 请在 M4 Mac 上使用 -march=armv8-a+sme 编译" << std::endl;
    }

    return 0;
}

#else

int main() {
    std::cout << "当前编译器/平台不支持 SME。" << std::endl;
    std::cout << "请在 M4 Mac 上使用: clang++ -march=armv8-a+sme -o sme_demo sme_demo.cpp" << std::endl;
    return 1;
}

#endif
