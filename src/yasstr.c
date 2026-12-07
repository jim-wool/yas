#include "../include/yasstr.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

char **yasstr_split(char *string, const char delim, int *n) {
    if (string == NULL) return NULL;
    int slen = strlen(string);
    if (slen < 2) return NULL;
    int items = 0;
    for (int i = 0; i < slen; i++) {
        if (string[i] == delim) items++;
    }
    items++;
    *n = items;
    char **result = (char **)malloc(sizeof(char *) * items);
    if (result == NULL) {
        perror("Failed to malloc: yasstr");
        return NULL;
    }
    int index = 0;
    int size = 0;
    for (int i = 0; i < slen; i++) {
        if (string[i] == delim || i == slen - 1) {
            *(result + index) = (char *)malloc(sizeof(char) * (size + 1));
            if (*(result + index) == NULL) {
                perror("Failed to malloc: yasstr");
                return NULL;
            }
            size = 0;
            index++;
        } else if (i == slen - 1) {
            *(result + index) = (char *)malloc(sizeof(char) * (size + 2));
            if (*(result + index) == NULL) {
                perror("Failed to malloc: yasstr");
                return NULL;
            }
            size = 0;
            index++;
        }
        else size++;
    }
    if (string[slen - 1] == delim) {
        *(result + index) = (char *)malloc(sizeof(char) * (size + 1));
        if (*(result + index) == NULL) {
            perror("Failed to malloc: yasstr");
            return NULL;
        }
    }
    index = 0;
    int jj = 0;
    for (int j = 0; j < slen; j++) {
        if (string[j] != delim) {
            *(*(result + index) + jj) = string[j];
            jj++;
        } else {
            *(*(result + index) + jj) = '\0';
            jj = 0;
            index++;
        }
    }
    *(*(result + index) + jj) = '\0';
    return result;
}

void yasstr_split_cleanup(char **splitted, int n) {
    if (splitted == NULL) return;
    for (int i = 0; i < n; i++) {
        free(*(splitted + i));
    }
    free(splitted);
}