#include "SWLIE.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

long long del_count = 0;

void IEFunc(){
    del_count = 0;

    for(long long i = 0; i < dir_item_lenth; i++){
        if(dir_item[i] == NULL) continue;

        for(long long j = 0; j < file_item_lenth; j++){
            if(j == 0) continue;
            if(file_item[j] == NULL) continue;

            strtok(file_item[j], " ");
            strtok(NULL, " ");
            char* now_file_id = strtok(NULL, " ");

            if(now_file_id != NULL && strcmp(now_file_id, dir_item[i]) == 0){
                file_item[j] = NULL;
                del_count += 1;
            }
        }
    }

    printf("└────相同mod: %d", del_count);
}