#include <stdio.h>
#include <string.h>
#include "sort.h"

/// @brief Échange deux éléments fileInfo dans un tableau
/// @param a Premier élément à échanger
/// @param b Deuxième élément à échanger  
/// @return (void)
static void swap(fileInfo* a , fileInfo* b){
    fileInfo temp = *a;
    *a = *b;
    *b = temp;
}
/// @brief Partitionne un tableau pour le tri rapide (quicksort)
/// @param arr Tableau de fileInfo à partitionner
/// @param small Indice de début
/// @param big Indice de fin  
/// @return Position finale du pivot
static int partition(fileInfo* arr , int small , int big){

    fileInfo pivot = arr[big];
    int i = small-1;

    for (int j = small; j < big; j++)
    {
        if(strcmp(arr[j].name , pivot.name) < 0){
            i++;
            swap(&arr[i] , &arr[j]);
        }
    }
    i++;
    swap(&arr[i], &arr[big]);
    return i;
    
}
/// @brief Trie un tableau de fichiers par ordre alphabétique des noms
/// @param arr Tableau de fileInfo à trier
/// @param small Indice de début du segment à trier
/// @param big Indice de fin du segment à trier
/// @return (void)

void quickSort(fileInfo*  arr , int small , int big){

    if (small < big)
    {
        int pivot = partition(arr , small , big);
        quickSort(arr , small , pivot-1);
        quickSort(arr , pivot + 1 , big);
    }
}