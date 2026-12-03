# fork()

**defined in**: unistd.h

Everything after the fork() call will be executed twice

```c
fork();
printf("hello");
// prints hello twice
```

pid values:
    - 0: Child process
    - > 0: Main process
    - < 0: Failure

```c
pid_t id = fork();
if (id == -1) {
    printf("failed to fork");
} else if (id == 0) {
    printf("Child");
} else {
    printf("Parent");
}
```

```c
fork();
fork();
fork();
printf("hello");
// gets printed 2^3 times
//           |-----------
// ----------|              type shit
//           |-----------
```

# wait()

**defined in**: sys/wait.h

stop the execution until a child process has finished executing

example use case: print numbers from 1 to 5 in the child process, and from 6 to 10 in the parent process

```c
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
// #include <sys/types.h>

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
```

this prints 1 2 3 4 5 6 7 8 9 10