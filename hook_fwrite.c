// 文件名: hook_fwrite.c
#define _GNU_SOURCE
#include <stdio.h>
#include <dlfcn.h>
#include <string.h>
#include <unistd.h>

// 定义原始fwrite函数指针类型
typedef size_t (*fwrite_func_t)(const void *ptr, size_t size, size_t nmemb, FILE *stream);

// 声明原始fwrite函数指针
static fwrite_func_t original_fwrite = NULL;

// 我们的fwrite覆盖函数
size_t fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream) {
    // 获取原始fwrite函数地址
    if (!original_fwrite) {
        original_fwrite = (fwrite_func_t)dlsym(RTLD_NEXT, "fwrite");
        if (!original_fwrite) {
            fprintf(stderr, "无法获取原始fwrite函数地址\n");
            return 0;
        }
    }
    
    // 添加我们的自定义逻辑 - 在这里我们简单地将要写入的内容打印到stderr
    fprintf(stderr, "[HOOK] fwrite被调用，写入 %zu 个字节\n", size * nmemb);
    
    // 调用原始fwrite函数
    size_t result = original_fwrite(ptr, size, nmemb, stream);
    
    // 返回原始函数的结果
    return result;
}

