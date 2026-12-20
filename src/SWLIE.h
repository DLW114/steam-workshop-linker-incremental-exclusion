#ifndef STRLIST_H
#define STRLIST_H

//-------------------------argv var----------------------------

// 程序模式
extern const char* mode;

// IE模式所用参数
extern const char* target_dir_path;
extern const char* file_path;

// 输出目录
extern const char* output_path;


//-------------------------get_argv.c----------------------------

extern void get_argv(int argc, char **argv);

//-------------------------execf.c----------------------------

extern void exec_function();

//-------------------------IEMain.c----------------------------

extern void IEMain();

//-------------------------getdir.c----------------------------

extern char** dir_item;
extern long long dir_item_lenth;
extern void getdir();

//-------------------------getfile.c----------------------------

extern char** file_item;
extern long long file_item_lenth;
extern void getfile();

//-------------------------IEF.c----------------------------

extern long long del_count;
extern void IEFunc();

//-------------------------save_file.c----------------------------

extern void IE_save_file();

#endif