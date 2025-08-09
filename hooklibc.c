// 文件名: test_fwrite.c
#include <stdio.h>
#include <string.h>

int main() {
    const char *message = "这是一条测试消息\n";
    FILE *file = fopen("test_output.txt", "w");
    
    if (!file) {
        perror("无法打开文件");
        return 1;
    }
    
    printf("准备写入文件...\n");
    fwrite(message, strlen(message), 1, file);
    printf("写入完成\n");
    
    fclose(file);
    return 0;
}

