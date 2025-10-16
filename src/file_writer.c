#include <sys/stat.h>
#include "file_writer.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *get_home() {
    char *home = getenv("HOME");
    if (!home) {
        fprintf(stderr, "HOME not set\n");
        exit(EXIT_FAILURE);
    }
    return home;
}

char *concat_create(char *str_a, char *str_b) {
    const size_t len = strlen(str_a) + strlen(str_b) + 1;
    char *str = malloc(len);
    if (!str) {
        fprintf(stderr, "malloc failed\n");
        exit(EXIT_FAILURE);
    }
    strcpy(str, str_a);
    strcat(str, str_b);
    return str;
}

char *dir_path_create() {
    char *home = get_home();
    char *rel = FILE_LOCATION_DIR_REL;
    char *path = concat_create(home, rel);
    return path;
}

char *file_path_create() {
    char *dir_path = dir_path_create();
    char *file_name = FILE_NAME;
    char *path = concat_create(dir_path, file_name);
    free(dir_path);
    return path;
}

int dir_exists() {
    char *path = dir_path_create();
    struct stat buf;
    const int ret = stat(path, &buf) == 0;
    printf("path: %s\n", path);
    free(path);
    return ret;
}

int make_dir() {
    char *path = dir_path_create();
    int ret = 1;
    if (!dir_exists()) {
        ret = mkdir(path, 0755);
    }
    free(path);
    return ret;
}

void init_file() {
    make_dir();
    char *path = file_path_create();
    FILE *file = fopen(path, "w");
    fprintf(file, "No media playing");
    fclose(file);
    free(path);
}

void update_file(char *str) {
    char *path = file_path_create();
    FILE *file = fopen(path, "w");
    fprintf(file, "%s", str);
    fclose(file);
    free(path);
}

FILE *open_file() {
    char *path = file_path_create();
    FILE *file = fopen(path, "w");
    free(path);
    return file;
}