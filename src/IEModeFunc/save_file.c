#include "SWLIE.h"
#include <stdio.h>

void IE_save_file(){
    if(output_path == NULL) return;

    FILE* output = fopen(output_path, "w");
    if(output == NULL) return;

    for(long long i = 0; i < file_item_lenth; i++){
        if(file_item[i] == NULL) continue;

        if(fputs(file_item[i], output) == EOF){
            fclose(output);
            return;
        }
        if(fputs("\n", output) == EOF){
            fclose(output);
            return;
        }
    }

    fclose(output);
}