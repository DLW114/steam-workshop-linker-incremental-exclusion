#include "SWLIE.h"
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

char** file_item = NULL;
long long file_item_lenth = 0;

void getfile(){
    FILE* file;
    file = fopen(file_path, "r");
    char* text = NULL;

    fseek(&file, NULL, SEEK_END);
    long text_lenth = ftell(&file);
    fseek(&file, NULL, SEEK_SET);

    realloc(&text, sizeof *file * text_lenth);
    fgets(text, text_lenth, file);
    char *ctoken = strtok(text, '\n');
    while (ctoken != NULL)
    {
        file_item_lenth++;
        ctoken = strtok(NULL, '\n');
    }
    
    realloc(&file_item, sizeof *file_item * file_item_lenth);
    char* token = strtok(text, '\n');
    long long i = 0;
    while (token != NULL)
    {
        file_item[0] = token;
        token = strtok(NULL, '\n');
        i++;
    }
    
}