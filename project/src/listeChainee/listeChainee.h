
#include "../doublonstypes.h"

#ifndef LISTECHAINEE_H
#define LISTECHAINEE_H

typedef struct node {
    fileInfo val ;
    struct node* next ;
}list ; 


list* l_init(); // initialise une liste chainee de fileinfo a NULL
int l_len(list *c_ListFiles); // donne la longueur d"une liste chainee de fileinfo



 /*
    _____________________________________________________________________________________
   |_______________________________ATTENTION /!\_________________________________________|
   |        fileInfo file : est la valeur du noeud qu'on veut ajouter                    |   
   |-------------------------------------------------------------------------------------|
   |       c_ListFiles : la liste de fileInfo a laquel on ajoute le noeud                |
   |_____________________________________________________________________________________|
 
 
   */

//FONCTIONS AJOUT NOEUD 
void l_add_first(fileInfo file, list **c_ListFiles);//ajout de noeud en tete 
void l_add_last(fileInfo file, list **c_ListFiles);// ajout en queue 

//FONCTIONS SUPPRESSION NOEUD
void l_rm_fst(list** c_ListFiles);// suppression en tete
void l_rm_lst(list** c_ListFiles);//suppression en queue

//GETTERS
fileInfo l_get_fst(list *c_ListFiles);//recupere la valeur en premiere case (fileInfo)
fileInfo l_get_lst(list *c_ListFiles);//recupere la valeur en derniere case (fileInfo)

//FONCTIONS AFFICHAGES

void l_print_list(list *c_ListFiles);//affiche la liste chainee en parametre /!\ que les nons de fichiers

void l_free (list** c_ListFiles);//libere la memoire occupee par tout les noeud de la liste en parametre

#endif
