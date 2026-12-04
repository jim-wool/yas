#include "include/yasstr.h"
#include <stdio.h>

int main() {
    const char *mystr = "HOLY SCHMOLY 20 DOLLARS 71 CENTS?";
    int n;
    char ** result = yasstr_split(mystr, ' ', &n);
    printf("found %d elements\n", n);
    for (int i = 0; i < n; i++) {
        printf("%s\n", result[i]);
    }
    yasstr_split_cleanup(result, n);
    return 0;
}