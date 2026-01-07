#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../doublonstypes.h"
#include <time.h>
#include "sort.h"

//COMPILATION gcc -o main main.c sort.c ../doublonstypes.h

void swap(fileInfo* a , fileInfo* b){
    fileInfo temp = *a;
    *a = *b;
    *b = temp;
}

int main (int argc , char* argv[]){
    
    assert(argc == 1);
    
    fileInfo a, b, c, d, e, f;

    a.name = "a.txt";
    b.name = "b.txt";
    c.name = "c.txt";
    d.name = "d.txt";
    e.name = "e.txt";
    f.name = "f.txt";

    a.path = "random/path";
    b.path = "random/path";
    c.path = "random/path";
    d.path = "random/path";
    e.path = "random/path";
    f.path = "random/path";

    srand(time(NULL));

    fileInfo files[6]= { a , b , c , d , e , f };

    printf("##### TABLEAU AVANT TRI DEJA TRIER ##### \n\n");
    for (int i = 0; i < 6; i++)
    {
        printf("%s , %s\n", files[i].name, files[i].path);
    }

    printf("\n\n##### TABLEAU APRES MELANGE #####\n\n");
    for (int i = 0; i < 6; i++)
    {
        int r = rand() % 6;
        swap(&files[r], &files[i]);
        
    }
    for (int i = 0; i < 6; i++)
    {
        printf("%s %s\n", files[i].name , files[i].path);
    }

    printf("\n\n##### TABLEAU APRES TRI #####\n\n");
    quickSort(files , 0 , 5);
    for (int i = 0; i < 6; i++)
    {
        printf("%s %s\n", files[i].name , files[i].path);
    }

    return EXIT_SUCCESS;
}