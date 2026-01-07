#define _GNU_SOURCE
#include "doublons.h"
#include "../doublonstypes.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>


//command line for compilation  = gcc -Wall -Wextra -g -o main main.c doublons.c ../sort/sort.c -I. -Isort
//example calls = ./main || ./main absolute_dir || ./main relative_dir
int main(int argc, char *argv[]) {
    assert(argc > 1); // Require directory argument

    const char* test_dir = argv[1];

    printf("=== Test du module doublons ===\n\n");

    // Test nb_dir
    int dir_count = nb_dir(test_dir);
    printf("Nombre de répertoires dans '%s': %d\n", test_dir, dir_count);

    // Test getAllFiles
    printf("\n=== Liste des fichiers ===\n");
    fileArray files = getAllFiles(test_dir);
    for (int i = 0; i < files.size; i++) {
        printf("Fichier %d: %s (chemin: %s)\n", i+1, files.files[i].name, files.files[i].path);
    }

    // Test file_occ
    printf("\n=== Occurrences des fichiers ===\n");
    allOcc occs = file_occ(test_dir);

    // Test getsizes
    allsize s = getsizes();
    printf("\nTotal: nb_dir = %d, nb_files = %d\n", s.nb_dir_tot, s.nb_files_tot);

    // Clean up
    reset_fileArr(files);
    for (int i = 0; i < occs.size; i++) {
        free(occs.occs[i].nom);
    }
    free(occs.occs);

    printf("\n=== Test terminé ===\n");
    return 0;
}
