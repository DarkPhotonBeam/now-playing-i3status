#ifndef FILE_WRITER_H
#define FILE_WRITER_H

#define FILE_LOCATION_DIR_REL "/.local/share/now-playing-i3status/"
#define FILE_NAME "status.txt"
#include <stdio.h>

void init_file();
void update_file(char *str);
FILE *open_file();

#endif // FILE_WRITER_H