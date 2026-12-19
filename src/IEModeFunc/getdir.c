#include "SWLIE.h"
#include <dirent.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

char **dir_item = NULL;
long long dir_item_lenth = 0;

static int is_target_dir(const char *root, const struct dirent *td)
{
    if (strcmp(td->d_name, ".") == 0 ||
        strcmp(td->d_name, "..") == 0)
        return 0;

    char full[PATH_MAX];
    int n = snprintf(full, sizeof(full), "%s/%s", root, td->d_name);
    if (n < 0 || (size_t)n >= sizeof(full))
        return 0;

    struct stat st;
    if (lstat(full, &st) != 0)
        return 0;

    return S_ISDIR(st.st_mode);
}

void getdir(void)
{
    if (target_dir_path == NULL) {
        fprintf(stderr, "target_dir_path is NULL\n");
        return;
    }

    DIR *dir = opendir(target_dir_path);
    if (dir == NULL) {
        perror("opendir");
        return;
    }

    // 计算大小
    struct dirent *td;
    size_t count = 0;
    while ((td = readdir(dir)) != NULL) {
        if (is_target_dir(target_dir_path, td))
            count++;
    }

    // 分配内存
    char **tmp = realloc(dir_item, count * sizeof *dir_item);
    if (count > 0 && !tmp) {
        perror("realloc");
        closedir(dir);
        return;
    }
    dir_item = tmp;
    dir_item_lenth = 0;

    // 赋值
    rewinddir(dir);
    size_t i = 0;
    while ((td = readdir(dir)) != NULL) {
        if (!is_target_dir(target_dir_path, td))
            continue;

        dir_item[i] = strdup(td->d_name);   // copy
        if (!dir_item[i]) {
            perror("strdup");
            break;
        }
        i++;
    }

    dir_item_lenth = i;
    closedir(dir);
}