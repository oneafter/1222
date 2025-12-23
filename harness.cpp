#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include "opencc/SimpleConverter.hpp"

// AFL++ Persistent Mode 宏
__AFL_FUZZ_INIT();

int main(int argc, char** argv) {
    // 1. 初始化转换器
    opencc::SimpleConverter* converter = nullptr;
    try {
        // s2t.json 是最常用的配置 (简体到繁体)，也可以换成 t2s.json
        converter = new opencc::SimpleConverter("s2t.json");
    } catch (const std::exception& e) {
        std::cerr << "Failed to load config: " << e.what() << std::endl;
        return 1;
    }

    unsigned char* buf = __AFL_FUZZ_TESTCASE_BUF;

    // --- Persistent Loop: 进程常驻 ---
    while (__AFL_LOOP(10000)) {
        int len = __AFL_FUZZ_TESTCASE_LEN;
        
        if (len > 0) {
            // 构造输入字符串
            std::string input(reinterpret_cast<char*>(buf), len);

            try {
                // 2. 调用核心转换函数
                std::string output = converter->Convert(input);
                
                // 这里的 output 只是为了防止编译器优化掉 Convert 调用
                volatile size_t out_len = output.length();
                (void)out_len; 

            } catch (const std::exception& e) {
                // 捕获普通异常
            }
        }
    }

    delete converter;
    return 0;
}
