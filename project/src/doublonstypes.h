#ifndef DOUBLONSTYPES_H
#define DOUBLONSTYPES_H

typedef struct fileInfo
{
    char* name ;
    char* path;

}fileInfo;


typedef struct {
    fileInfo* files;
    int size;
} fileArray;
typedef struct file_nb_occ{
    char * nom ;
    int nb_occ;
} file_nb_occ;

typedef struct {
    file_nb_occ* occs;
    int size;
} allOcc;

typedef struct {
    int nb_files_tot;
    int nb_dir_tot;
    
}allsize;

#endif