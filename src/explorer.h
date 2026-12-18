#ifndef EXPLORER_H
#define EXPLORER_H
#include <dirent.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    char* name;
    bool is_dir;
} ExplorerEntry; 

typedef struct {
    ExplorerEntry* entries;
    char* path;
    size_t count;
    size_t capacity;
    size_t selected;
} Explorer;

int add_entry(Explorer* ex, ExplorerEntry e);
int load_directories(Explorer* ex, const char* path);

int is_directory(const char* path);

#endif // !EXPLORER_H
