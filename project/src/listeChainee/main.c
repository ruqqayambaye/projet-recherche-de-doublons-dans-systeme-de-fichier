#include <stddef.h>   /* size_t */
#include <stdlib.h>   /* malloc, free */
#include <dirent.h>   /* opendir, readdir, closedir */
#include <sys/stat.h> /* stat, S_ISREG */
#include <stdbool.h> 
#include <string.h> 
#include <assert.h>
#include <stdio.h>

// gcc -Wall -Wextra -g -o main main.c ../doublonstypes.h
int main(){
    printf("%d" , 5);
    return 0;
}