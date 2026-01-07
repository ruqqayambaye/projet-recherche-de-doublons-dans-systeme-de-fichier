/**
 * @file comparaison.c
 * @brief Gestion de la comparaison et suppression des fichiers en double
 */
#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <stdbool.h>
#include "comparaison.h"
#include "../doublons/doublons.h"
#include "../doublonstypes.h"
#include "../doublonstypes.h"


/**
 * @var Initrash
 * @brief Variable statique indiquant si la corbeille a été initialisée
 */
static bool Initrash = false;

/**
 * @brief Crée le dossier de corbeille s'il n'existe pas
 */
void create_trash()
{
    if (Initrash == false)
    {
        mkdir(TRASH_PATH, 0750);
        Initrash = true;
    }
}

/**
 * @brief Ajoute une liste en tête d'une liste de listes
 * 
 * Cette fonction insère une nouvelle liste chainée au début d'une liste de listes.
 * Elle est utilisée pour construire la structure de regroupement des fichiers en double.
 * 
 * @param l Liste de listes existante (peut être NULL)
 * @param new_list Nouvelle liste à ajouter en tête
 * @return listoflists* Pointeur vers la nouvelle tête de liste
 */
listoflists* add_fst(listoflists *l, list *new_list) {
    if (new_list == NULL) return l;

    listoflists *new_node = malloc(sizeof(listoflists));
    if (!new_node) return l;

    new_node->vals = *new_list;
    new_node->next = l;

    return new_node;
}

/**
 * @brief Extrait le nom de fichier à partir d'un chemin complet
 * @param path Chemin complet du fichier
 * @return const char* Pointeur vers le nom du fichier dans la chaîne originale
 */
const char* get_filename(const char* path) {
    const char *p = strrchr(path, '/');
    if (p == NULL)
        return path;
    return p + 1;
}

/**
 * @brief Regroupe les fichiers ayant le même nom ET le même contenu
 * @param files Tableau de fichiers à analyser
 * @param file Fichier de référence pour la comparaison
 * @return listoflists* Liste de groupes de fichiers en double
 */
listoflists* list_same_files(fileArray files, const char* file) {
    listoflists *lists = NULL;
    list *current_list = l_init();

    if(files.size == 0){
        return lists;
    }
    
    const char* filename = get_filename(file);

    // Find all files with matching name and content
    int i = 0;
    while(i < files.size && strcmp(files.files[i].name, filename) == 0){
        if(same_two_files(files.files[i].path, file)){
            l_add_first(files.files[i], &current_list);
        }
        i++;
    }
    
    // Only add non-empty list
    if(l_len(current_list) > 0) {
        lists = add_fst(lists, current_list);
    } else {
        l_free(&current_list);
    }
    
    return lists;
}

/**
 * @brief Supprime les fichiers en double en les déplaçant vers la corbeille
 * @param lists Liste de groupes de fichiers en double
 */
void remove_files_in_gpath(listoflists *lists) {
    create_trash();

    listoflists *current_group = lists;
    
    while(current_group != NULL) {
        list *current_file = &current_group->vals;
        bool is_first = true;
        
        while(current_file != NULL) {
            // Keep the first file, move the rest to trash
            if(!is_first) {
                int taille = strlen(TRASH_PATH) + strlen(current_file->val.name) + 2;
                char *new_path = malloc(taille);
                if(!new_path) {
                    perror("malloc");
                    current_file = current_file->next;
                    continue;
                }
                snprintf(new_path, taille, "%s/%s", TRASH_PATH, current_file->val.name);

                printf("Moving %s -> %s\n", current_file->val.path, new_path);
                if(rename(current_file->val.path, new_path) != 0) {
                    perror(current_file->val.path);
                }
                free(new_path);
            }
            
            is_first = false;
            current_file = current_file->next;
        }
        
        current_group = current_group->next;
    }
}

/**
 * @brief Compare le contenu de deux fichiers octet par octet
 * @param file1 Chemin vers le premier fichier
 * @param file2 Chemin vers le deuxième fichier
 * @return bool 
 */
bool same_two_files(const char* file1, const char* file2){
    FILE *f1 = fopen(file1, "rb");
    FILE *f2 = fopen(file2, "rb");

    if(f1 == NULL || f2 == NULL)
    {
        if(f1) fclose(f1);
        if(f2) fclose(f2);
        return false;
    }

    int carac1;
    int carac2;
    do
    {
        carac1 = fgetc(f1);
        carac2 = fgetc(f2);

        if(carac1 != carac2)
        {
            fclose(f1);
            fclose(f2);
            return false;
        }
    }
    while (carac1 != EOF && carac2 != EOF);

    fclose(f1);
    fclose(f2);
    return true;
}