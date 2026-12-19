#include "SWLIE.h"
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

char** file_item = NULL;
long long file_item_lenth = 0;

void getfile(){
    if (file_path == NULL){
        fprintf(stderr, "file_path is NULL\n");
        return;
    }

    FILE* file = fopen(file_path, "r");
    if (file == NULL){
        perror("fopen");
        return;
    }

    fseek(file, 0L, SEEK_END);
    long text_lenth = ftell(file);
    fseek(file, 0L, SEEK_SET);

    if (text_lenth < 0){
        perror("ftell");
        fclose(file);
        return;
    }

    char* text = malloc((size_t)text_lenth + 1);
    if (text == NULL){
        perror("malloc");
        fclose(file);
        return;
    }
    size_t nread = fread(text, 1, (size_t)text_lenth, file);
    text[nread] = '\0';
    fclose(file);

    // strtok 会原地破坏字符串，先备份一份
    char* text_orig = malloc(nread + 1);
    if (text_orig == NULL){
        perror("malloc");
        free(text);
        return;
    }
    memcpy(text_orig, text, nread + 1);

    // 第一遍：数行数
    file_item_lenth = 0;
    char* ctoken = strtok(text, "\n");
    while (ctoken != NULL){
        file_item_lenth++;
        ctoken = strtok(NULL, "\n");
    }

    if (file_item_lenth == 0){
        free(text_orig);
        free(text);
        return;
    }

    // 一次性分配
    char** tmp = realloc(file_item, sizeof *file_item * (size_t)file_item_lenth);
    if (tmp == NULL){
        perror("realloc");
        free(text_orig);
        free(text);
        return;
    }
    file_item = tmp;

    // 第二遍：填，strdup 拷贝，否则是悬空指针
    long long i = 0;
    char* token = strtok(text_orig, "\n");
    while (token != NULL){
        file_item[i] = strdup(token);
        if (file_item[i] == NULL){
            perror("strdup");
            break;
        }
        token = strtok(NULL, "\n");
        i++;
    }
    file_item_lenth = i;

    free(text_orig);
    free(text);
}