#include "../include/yasstr.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

char **yasstr_split(char *string, const char delim, int *n) {
    if (string == NULL) return NULL;
    int slen = strlen(string);
    if (slen < 2) return NULL;
    // allocate the array
    // find the number of elements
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
    // loop through each substring
    char *start = string;
    int i = 0;
    while (*start != '\0') {
        char *end = start;
        while (*end != delim) end++;
        int subsize = end - start + 1; // for the null terminator
        *(result + i) = (char *)malloc(sizeof(char) * subsize);
        if (*(result + i) == NULL) {
            perror("Failed to malloc: yasstr");
            return NULL;
        }
        i++;
        start = end + 1;
    }
    // loop through each substring and fill
    *start = string;
    int index = 0;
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
    *(*(result + index) + jj + 1) = '\0';
    return result;
}

void yasstr_split_cleanup(char **splitted, int n) {
    for (int i = 0; i < n; i++) {
        free(*(splitted + i));
    }
    free(splitted);
}