#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "comparaison.h"
#include "../doublons/doublons.h"
#include "../remove/remove.h"

//mygcc -o test_compare main.c comparaison.c ../doublons/doublons.c ../sort/sort.c -I..

int main(int argc, const char* argv[] )
{
   
    if(argc < 3) {
        printf("Usage: %s <file1> <file2>\n", argv[0]);
        return 1;
    }
    fileArray files = getAllFiles(".");
    listoflists *lists = list_same_files(files, argv[1]);
    remove_files_in_gpath(lists);
    free_fileArray(&files);
    free_listoflists(&lists);
    return 0;
}