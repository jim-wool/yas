#ifndef YASSTR_H
#define YASSTR_H

char **yasstr_split(char *string, const char delim, int *n);
void yasstr_split_cleanup(char **splitted, int n);

#endif