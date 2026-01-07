#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>

#include "../doublons/doublons.h"
#include "remove.h"

static bool Initrash = false;//pour préserver le résulatat

/// @brief cette fonction permet de créer la corbeille(removedfiles)
/// @param  void
static void create_trash(void)
{
    if (!Initrash) {
        mkdir(TRASH_PATH, 0750);// user : tout, groupe : lire et écrire et 0 pour other
        Initrash = true;
    }
}

/// @brief cette fonction déplace les fichiers en doublon vers la corbeille
/// @param test_dir répertoire à analyser
/// @return un tableau de tous les fichiers déplacés vers la corbeille
fileArray mvfiles(const char* test_dir)
{
    create_trash();
    fileArray files = getAllFiles(test_dir);//récupère tous les fichiers du répertoire

    printf("Nombre de fichiers trouvés: %d\n", files.size);

    for (int i = 0; i < files.size - 1; ++i) {
        printf("Comparaison %s vs %s\n", files.files[i].name, files.files[i + 1].name);

        if (strcmp(files.files[i].name, files.files[i + 1].name) != 0)
            continue;//si noms différents, passer au suivant

        printf("Doublon %s\n", files.files[i].name);

        
        const char *path = files.files[i].path;

        if (path == NULL) continue;//vérifie si le chemin est valide

        
        size_t safe_len = strlen(path) + 1;
        char *safe_name = malloc(safe_len); 

        if (!safe_name)  continue;
        strcpy(safe_name, path);

        char *p = safe_name;// remplace les '/' par '_' pour éviter les conflits
        while (*p) {
            if (*p == '/') *p = '_';
            p++;
        }
        if (safe_name[0] == '.') safe_name[0] = 'F';
        

        size_t new_path_size = strlen(TRASH_PATH) + 1 + strlen(safe_name) + 1; 
        char *new_path = malloc(new_path_size); 
        if (!new_path) {
            free(safe_name);
            continue;
        }
        snprintf(new_path, new_path_size, "%s/%s", TRASH_PATH, safe_name);
        printf("Déplacement vers: %s\n", new_path);

        if (rename(path, new_path) == 0) {
            printf("%s déplacé vers %s\n", files.files[i].name, new_path);
        } else {
            printf("%s non déplacé\n", files.files[i].name);
        }

        free(safe_name);
        free(new_path);
    }

    /* return new listing of trash (caller must free) */
    return getAllFiles(TRASH_PATH);
}

