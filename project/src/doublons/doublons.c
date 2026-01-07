#define _GNU_SOURCE
#include "doublons.h"
#include "../doublonstypes.h"
#include "../sort/sort.h"

#include <stddef.h>   /* size_t */
#include <stdlib.h>   /* malloc, free */
#include <dirent.h>   /* opendir, readdir, closedir */
#include <sys/stat.h> /* stat, S_ISREG */
#include <stdbool.h> 
#include <string.h> 
#include <assert.h>
#include <stdio.h>
/// @brief Fonction qui construit un chemin complet en combinant un répertoire et un nom de fichier.
// Elle vérifie d'abord que les paramètres ne sont pas NULL, puis calcule la longueur des chaînes, alloue la mémoire nécessaire
//et utilise snprintf pour former le chemin avec un séparateur "/".
/// @param dir (directory)
/// @return le chemin complet qui relie le repertoire ou chemin pris en parametre et le fichier 



char* getPath(const char *dir, const char *name) {
    if (dir == NULL || name == NULL) {
        fprintf(stderr, "Error: path or filename NULL\n");
        return NULL;
    }
    int len_dir = strlen(dir);
    int len_name = strlen(name); 
    char *result = (char*)malloc((len_dir + len_name + 2) * sizeof(char)); // +2 for '/' and '\0'
    assert(result != NULL); 
    snprintf(result, len_dir + len_name + 2, "%s/%s", dir, name); //stock le chemin formaté (%s/%s) dans result
    return result;
}




/// @brief la fonction retourne le nombre de repertoire contenue dans un chemin on utilise un compteur 
/// qu'on incrémente à chaque fois qu'on franchit un sous-repertoire
/// @param dir 
/// @return le nombre de repertoire 



int nb_dir(const char* dir) {
    assert(dir != NULL && dir[0] != '\0');
    int count = 0;
    DIR *d = opendir(dir);
    if (!d) return count; // si d null retourne count (condition d'arrêt)

    struct dirent *entry; // ptr pour parcourir les entrées du répertoire
    while ((entry = readdir(d)) != NULL) { 
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            if (entry->d_type == DT_DIR) // si rep et pas dans . ou ..
            count++;
    }}

    closedir(d); 
    return count;
} 



   
static allsize sizes; // variable globale stock les tailles totales fichiers + dir 

/// @brief Retourne le nombre de fichiers et de repertoire compté
/// @param 
/// @return Structure allsize contenant nb_files_tot et nb_dir_tot

allsize getsizes (){
    return sizes; 

}





/// @brief La fonction getall parcourt récursivement un répertoire et compte tous les fichiers et sous-répertoires
/// @param dir Chemin du répertoire à analyser
/// @return Structure allsize contenant le nombre total de fichiers (nb_files_tot) et de répertoires (nb_dir_tot)




static allsize getall(const char* dir) {
    
    assert(dir != NULL && dir[0] != '\0');
    DIR *d = opendir(dir);
    if (d == NULL) return sizes; // si d null retourne sizes (condition d'arrêt)
   
    struct dirent *current;
    while ((current = readdir(d)) != NULL) {
        if (strcmp(current->d_name, ".") == 0 || strcmp(current->d_name, "..") == 0)
        continue; // onsaute . et ..

        else{
        char *full_path = getPath(dir, current->d_name);
        struct stat stats; // nature des fichiers
        if (stat(full_path, &stats) == 0 && S_ISREG(stats.st_mode )) //si fichier regulier
            {
            sizes.nb_files_tot++;}
        else if (S_ISDIR(stats.st_mode)) { //si rep
            sizes.nb_dir_tot++;
            getall(full_path);  // Appel rec pour entrer dans le sous-rep 
        }
            free(full_path); //free de chemin alloué
            }

        }
    
    closedir(d);
    return sizes ;
}



/// @brief Réinitialise les structures globales avant une nouvelle utilisation
/// @param 
/// @return  (void)



static void reset_s(){
        sizes.nb_dir_tot = 1; // rep parent
        sizes.nb_files_tot = 0; 
    } 

void reset_fileArr(fileArray arr){
    for (int i = 0; i < arr.size; i++)
    {
        free((arr.files[i]).name);
        free((arr.files[i]).path);
    }
    free(arr.files);
}
  


 /// @brief Parcourt récursivement un répertoire et remplit un tableau avec les fichiers réguliers
/// @param dir Répertoire à parcourir
/// @param result Tableau de fileInfo à remplir
/// @param size Taille maximale du tableau
/// @param index Pointeur vers l'index courant dans le tableau
/// @return Rien (void)



static void getAllFiles_aux(const char* dir, fileInfo* result, int size, int *index) {
    DIR *d = opendir(dir);
    if (!d) return; //arret

    struct dirent *current;
    while ((current = readdir(d)) != NULL && *index < size) {
        if (strcmp(current->d_name, ".") != 0 && strcmp(current->d_name, "..") != 0 )
        
            {
        
            char *path = getPath(dir, current->d_name);
            struct stat stats;
            if (stat(path, &stats) == 0) {
                if (S_ISREG(stats.st_mode)) {
                    result[*index].name = strdup(current->d_name); //copie 
                    result[*index].path = path; // on affecte path 
                    (*index)++;
                } else if (S_ISDIR(stats.st_mode)) {
                    getAllFiles_aux(path, result, size, index); //appel rec rentre dans sous-rep
                    free(path); 
                } else {        // libération du chemin alloué
                    free(path);
                }
            } else {
                free(path);
            }
        }
    }
    closedir(d);
}


/// @brief Récupère tous les fichiers d'un répertoire, les trie et les retourne
/// @param dir Chemin du répertoire à analyser
/// @return Structure fileArray contenant tous les fichiers triés


fileArray getAllFiles(const char* dir) { //buffer de getallfiles_aux
    reset_s(); //reset de la var static sizes
    getall(dir); //calcul (nb files + nb dir)
    
    
    fileArray allfiles;
    allfiles.files = malloc(sizes.nb_files_tot * sizeof(fileInfo)); //alloc fileInfo * 
    
    int count = 0;
    getAllFiles_aux(dir, allfiles.files, sizes.nb_files_tot, &count); // appel de la fct aux avec bornes fixées
    
    quickSort(allfiles.files, 0, count - 1);
    allfiles.size = count;

   

    return allfiles;
}

/// @brief Affiche les fichiers en doublon c'ets à dire dont le nombre d'occurrence est superieur strictement à 1
/// @param occ Tableau contenant les noms de fichiers et leur nombre d'occurrences
/// @return  (void)


void display_occ(allOcc occ){
    assert(occ.occs!=NULL); // si tab occ vide 
    for (int i = 0; i < occ.size; i++) 
    {
        if (occ.occs[i].nb_occ>1)
        printf("Le fichier %s a %d occurences \n", occ.occs[i].nom , occ.occs[i].nb_occ);
    }
    
}

/// @brief Compte les occurrences de chaque fichier dans un répertoire
/// @param dir Chemin du répertoire à analyser
/// @return Tableau de allOcc (filenbocc *, sizeof Tab) avec les noms et nombre d'occurrences



allOcc file_occ(const char* dir) {
    //reset_s();
    fileArray allfiles = getAllFiles(dir);
    assert(allfiles.files);
    assert(allfiles.size > 0);
 
    allOcc actualres={ NULL , -1 }; // init à la valeur d'erreur
    file_nb_occ* results = malloc(allfiles.size * sizeof(file_nb_occ));
    if (!results) {
        fprintf(stderr, "Memory alloc failed for results\n");
        reset_fileArr(allfiles);
        return actualres; //retour de la valeur d'erreur
    }

    int res_count = 0; //compteur pour la taille de results

    int count = 1; //compteur occ
    for (int i = 0; i < allfiles.size - 1; i++) {
        if (strcmp(allfiles.files[i].name, allfiles.files[i + 1].name) == 0) {
            count++;
        } else {
            results[res_count].nom = strdup(allfiles.files[i].name); //copie 
            results[res_count].nb_occ = count; //affectation nb occ du fichier
            res_count++; 
            count = 1; // reset compteur
        }
    }
    results[res_count].nom = strdup(allfiles.files[allfiles.size - 1].name); //dernier fichier
    results[res_count].nb_occ = count; 
    res_count++; 
    // construction du resultat 
    actualres.occs = results; 
    actualres.size = res_count;
    display_occ(actualres); // affichage

    reset_fileArr(allfiles);//free

    return actualres;
}



