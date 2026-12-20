#include "SWLIE.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

long long del_count = 0;

void IEFunc(){
    del_count = 0;

    for(long long j = 0; j < file_item_lenth; j++){
        if(file_item[j] == NULL) continue;

        // strtok 会修改字符串，使用副本解析，避免破坏需要保留的行
        char* line = strdup(file_item[j]);
        if(line == NULL){
            perror("strdup");
            continue;
        }

        strtok(line, " ");
        strtok(NULL, " ");
        char* now_file_id = strtok(NULL, " ");

        // 兼容 CRLF 换行
        if(now_file_id != NULL){
            now_file_id[strcspn(now_file_id, "\r")] = '\0';
        }

        if(now_file_id != NULL){
            for(long long i = 0; i < dir_item_lenth; i++){
                if(dir_item[i] == NULL) continue;

                if(strcmp(now_file_id, dir_item[i]) == 0){
                    free(file_item[j]);
                    file_item[j] = NULL;
                    del_count += 1;
                    break;
                }
            }
        }

        free(line);
    }

    printf(" └────相同mod: %lld\n", del_count);
}
