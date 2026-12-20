#include "SWLIE.h"
#include <stdio.h>

void IEMain(){
    printf("获取文件夹内容...");
    fflush(NULL);
    getdir();
    printf("OK\n");

    printf("获取目标文件内容...");
    fflush(NULL);
    getfile();
    printf("OK\n");

    printf(" ┌剔除\n |\n");
    IEFunc();
    IE_save_file();
}
