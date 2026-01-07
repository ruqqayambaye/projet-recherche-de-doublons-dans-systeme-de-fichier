#ifndef COMPARAISON_H
#define COMPARAISON_H

#include <stdbool.h>
#include "../doublonstypes.h"
#include "../listeChainee/listeChainee.h"

#define TRASH_PATH "RemovedFiles"

// Structure : groupe de fichiers identiques (liste chaînée de listes)
typedef struct listoflists {
    list vals;                 
    struct listoflists *next;
} listoflists;

// Fonctions exportées
const char* get_filename(const char* path);
listoflists *list_same_files(fileArray files, const char* file);
bool same_two_files(const char* file1, const char* file2);
void remove_files_in_gpath(listoflists *lists);
listoflists* add_fst(listoflists *l, list *new_list);

#endif