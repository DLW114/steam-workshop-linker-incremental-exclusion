#include "SWLIE.h"

#define ARGH_IMPLEMENTATION
#include <argh.h>

// 默认为增量排除模式
const char* mode = "IE";

const char* target_dir_path = NULL;
const char* file_path = NULL;

const char* output_path = "output.txt";

void get_argv(int argc, char **argv){
    argh_parser argh;
    argh_init(&argh, "steam workshop linker incremental exclusion", "Modifiers for the steam-workshop-linker");

    argh_string(&argh, 'm', "mode", &mode, "程序模式(IE:增量剔除<默认>)");
    argh_string(&argh, 'd', "target-dir", &target_dir_path, "目标文件夹，默认输入应为模组文件夹");
    argh_string(&argh, 'i', "input-file", &file_path, "目标剔除文件");
    argh_string(&argh, 'o', "output", &output_path, "输出路径");

    argh_parse(&argh, argc, argv);

    exec_function();
}