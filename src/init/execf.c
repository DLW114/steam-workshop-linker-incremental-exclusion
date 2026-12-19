#include <stdio.h>
#include <string.h>
#include "SWLIE.h"

void exec_function(void)
{
    if (mode == NULL) {
        printf("[error] no mode\n");
        return;
    }

    if (strcmp(mode, "IE") == 0) {
        IEMain();
    }
    else {
        printf("[error] unknown mode\n");
        return;
    }
}