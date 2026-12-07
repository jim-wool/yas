#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include "include/yasstr.h"

int main() {
    char *line = NULL;
    char **args;
    int items;
    size_t len = 0;
    ssize_t read;
    while(1) {
        printf("yas > ");
        if ((read = getline(&line, &len, stdin)) == -1) break;
        line[strchr(line, '\n') - line] = '\0';
        char **args = yasstr_split(line, ' ', &items);
        if (args == NULL) break;
        char *cmd = args[0];
        if (strlen(cmd) < 2) continue;
        pid_t pid = fork();
        if (pid < 0) {
            perror("failed to create process");
            break;
        } else if (pid == 0) {
            if (execvp(cmd, args) == -1) {
                perror("oops");
                break;
            }
        } else {
            wait(NULL);
        }
    }
    free(line);
    yasstr_split_cleanup(args, items);
    return 0;
}