#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../doublons/doublons.h"
#include "remove.h"

//gcc -o test_remove main.c remove.c ../doublons/doublons.c ../sort/sort.c -I..


int main(int argc, char *argv[])
{
    assert(argc > 1);
    const char* test_dir = argv[1];

    printf("=== Test de mvfiles ===\n");
    fileArray files = mvfiles(test_dir); 
    
    printf("=== Contenu du dossier RemovedFiles ===\n");
    for (int i = 0; i < files.size; i++) 
    {  
        assert(files.files[i].name != NULL);
        printf("    -%s \n", files.files[i].name);
    }
    
    printf("=== Test terminé ===\n");

    // Libération complète du tableau files
    for (int i = 0; i < files.size; i++) {
        free(files.files[i].name);
        free(files.files[i].path);
    }
    free(files.files);

    // Appeler reset() seulement si tu veux réinitialiser pour une autre utilisation, mais pas avant le free !
    return 0;
}

