#include "../doublonstypes.h"
#ifndef DOUBLONS_H
#define DOUBLONS_H

//renvoie la string contenant le chemin dun fichier
char* getPath (const char * dir , const char* name);

//calcule et renvoie le nb de document
int nb_dir(const char* dir);

//recupere la liste de tous les fichiers et sous fichiers present ds repertoire et sous-rep
fileArray getAllFiles(const char* dir);

//affiche les fichiers avec leurs occurence et renvoie le tableau correspondant
allOcc file_occ(const char* dir);

//getters du nb de fichiers et de repertoire
allsize getsizes ();

//reset le fileArray en param
void reset_fileArr(fileArray arr);


fileArray getAllFiles(const char* dir);


char* getPath(const char *dir, const char *name);
//int file_occbis(fileInfo* files, const char* filename);
#endif 