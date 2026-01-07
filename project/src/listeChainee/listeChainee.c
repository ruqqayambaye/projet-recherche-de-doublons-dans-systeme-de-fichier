#include "listeChainee.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

list* l_init() {
    return NULL;
}

void l_add_first(fileInfo file, list **c_ListFiles) {
    list* newnode = malloc(sizeof(list));
    newnode->val = file;
    newnode->next = *c_ListFiles;
    *c_ListFiles = newnode;
}

void l_add_last(fileInfo file, list **c_ListFiles) {
    list* curr_n = *c_ListFiles;
    list* newnode = malloc(sizeof(list));
    newnode->val = file;
    newnode->next = NULL;
    
    if (curr_n == NULL) {
        *c_ListFiles = newnode;
    } else {
        while (curr_n->next != NULL) {
            curr_n = curr_n->next;
        }
        curr_n->next = newnode;
    }
}

void l_print_list(list *c_ListFiles) {
    list* curr_n = c_ListFiles;
    while (curr_n != NULL) { 
        printf("%s \n", curr_n->val.name);
        curr_n = curr_n->next;
    }
}

int l_len(list *c_ListFiles) { 
    int count = 0;
    list* curr_n = c_ListFiles;
    if (curr_n == NULL) {
        return count;
    }
    while (curr_n != NULL) {
        count++;
        curr_n = curr_n->next;
    }
    return count;
}

fileInfo l_get_fst(list *c_ListFiles) {
    assert(c_ListFiles != NULL);
    return c_ListFiles->val;
}

fileInfo l_get_lst(list *c_ListFiles) {
    list *curr_n = c_ListFiles;
    assert(curr_n != NULL);

    while (curr_n->next != NULL) {
        curr_n = curr_n->next;
    }
    return curr_n->val;
}

void l_rm_fst(list** c_ListFiles) {
    list* new_fst = (*c_ListFiles)->next;
    list* old_fst = (*c_ListFiles);
    free(old_fst);
    *c_ListFiles = new_fst;
}

void l_rm_lst(list** c_ListFiles) {
    list* new_lst;
    list* old_lst;
    list* curr_n = *c_ListFiles;
    if (curr_n == NULL)
        return;
    else if (curr_n->next == NULL) {
        *c_ListFiles = NULL;
        free(curr_n);
    } else {
        while (curr_n->next->next != NULL) {
            curr_n = curr_n->next;
        }
        new_lst = curr_n;
        new_lst->next = NULL;
        old_lst = curr_n->next;
        free(old_lst);
    }
}

void l_free(list** c_ListFiles) {
    while (*c_ListFiles != NULL) {
        l_rm_fst(c_ListFiles);
    }
}

