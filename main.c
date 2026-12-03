#include <stdio.h>
#include <unistd.h>
// #include <sys/types.h>
#include <sys/wait.h>

int main() {
    int n ;
    pid_t pid = fork();
    if (pid == 0) {
        printf("hello from child %d\n", pid);
        n = 1;
        
    } else {
        printf("hello from parent %d\n", pid);
        n = 6;
    }

    if (pid > 0) {
        wait(NULL);
    }
    
    for (int i = n; i < n + 5; i++) {
        printf("%d ", i);
        fflush(stdout);
        // usleep(10*1000);
        // non deterministic
    }
    if (pid > 0)
        printf("\n");
    return 0;
}