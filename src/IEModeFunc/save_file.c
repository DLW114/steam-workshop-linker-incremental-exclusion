#include "SWLIE.h"
#include <stdio.h>

void IE_save_file(){
    if(output_path == NULL){
        fprintf(stderr, "output_path is NULL\n");
        return;
    }

    FILE* output = fopen(output_path, "w");
    if(output == NULL){
        perror("fopen output");
        return;
    }

    for(long long i = 0; i < file_item_lenth; i++){
        if(file_item[i] == NULL) continue;

        if(fputs(file_item[i], output) == EOF){
            perror("fputs");
            fclose(output);
            return;
        }
        if(fputs("\n", output) == EOF){
            perror("fputs");
            fclose(output);
            return;
        }
    }

    if(fclose(output) != 0){
        perror("fclose output");
        return;
    }

    printf(" └────输出文件: %s\n", output_path);
}
