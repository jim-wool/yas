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

# Static vs Dynamic libraries

When a C program is compiled, the compiler generates object code. After generating the object code, the compiler also invokes linker. One of the main tasks for linker is to make code of library functions available to your program.

There are two approaches to this: by copying the code of library function to your object code or by making some arrangements so that the complete code of library functions is not copied, but made available at run-time (this last part sounds goated).


## Static linking:
Static linking creates larger binary files and need more space on disk and main meory.

File extension: .a in linux, .lib in windows

1. Create a C file that contains your lib functions
2. Create a Header file for the library
3. Compile to object code: gcc -c mylib/*.c -o mylib.o
4. Bundle everything into a .a file: ar rcs libmylib.a mylib.o (shit.a has to start with lib)
r: insert mylib.o into libmylib.a
c: create the archive if it doesn't already exist
s: write or update the symbol index, so linkers can find symbols in the archive efficiently.
5. write your main program and compile it with:
gcc -o file file.c -L . -lmylib

## Dynamic linking:
Dynamic linking doesn't require the code to be copied, it is done by just placing name of the library in the binary file. The actual linking
happens when the program is rann when both the binary file and the library are in memory.

File extension:.so in linux, .dll in windows

-fpic or -fPIC gcc option enables "position independent code" generation, which is a requirement for shared libraries.

3. Compile to object code with: gcc -Wall -fPIC -c libfiles.c
4. Bundle everything into a .so file with:
gcc -shared -o libmylib.so objectfiles.o

to fix the runtime errors:
export LD_LIBRARY_PATH=.
./main

or add an rpath during compile time:
gcc -o main -L . -lmylib -Wl,-rpath=.