#include "explorer.h"
#include <errno.h>
#include <unistd.h>
#include <string.h>

static int add_entry(Explorer* ex, ExplorerEntry e){
    if (ex->count == ex->capacity){
        size_t new_cap = ex->capacity ? ex->capacity * 2 : 4;
        ExplorerEntry* temp = realloc(ex->entries, new_cap * sizeof(ExplorerEntry));
        if (!temp) return -1;
        ex->entries = temp;
        ex->capacity = new_cap;
    }

    ex->entries[ex->count++] = e;
    return 0;
}

int load_directories(Explorer* ex){
    DIR* dir = opendir(".");

    if (dir == NULL){
        return (errno == ENOENT) ? -1 : 0;
        } 
    
    struct dirent* entry;

    while ((entry = readdir(dir)) != NULL){
        if (strcmp(entry->d_name, ".") == 0) continue;
        bool is_dir = (entry->d_type == DT_DIR);
        char* name = strdup(entry->d_name);
        if (!name) break;

        ExplorerEntry e;
        e.name = name;
        e.is_dir = is_dir;
        if (add_entry(ex, e) < 0){
            free(name);
            break;
        }
    }

    closedir(dir);
    return 0; 
}

void free_explorer(Explorer* ex){
    for (size_t i = 0; i < ex->count; i++) free(ex->entries[i].name);
    free(ex->entries);
    free(ex);
}

void move_left_ex(Explorer* ex){
    // Move up a dir level
}
void move_right_ex(Explorer* ex){
    // Move down a dir level
}
void move_up_ex(Explorer* ex){
    if (ex->current > 0){
        ex->current--;
    }
}
void move_down_ex(Explorer* ex){
    if (ex->current < ex->count - 1){
        ex->current++;
    }
}
