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
    size_t current;
    int top_row;
} Explorer;

int load_directories(Explorer* ex, const char* path);
int is_directory(const char* path);

void free_entries(Explorer* ex);
void free_explorer(Explorer* ex);

// Explorer Motions
void move_left_ex(Explorer* ex);
void move_right_ex(Explorer* ex);
void move_up_ex(Explorer* ex);
void move_down_ex(Explorer* ex);
#endif // !EXPLORER_H
