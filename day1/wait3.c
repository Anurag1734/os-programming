#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int status;

    pid_t child1 = fork();

    if (child1 < 0) {
        printf("Fork failed\n");
        return 1;
    }

    if (child1 == 0) {
        printf("Child 1 running\n");
        return 10;
    }

    // Parent creates Child 2
    pid_t child2 = fork();

    if (child2 < 0) {
        printf("Fork failed\n");
        return 1;
    }

    if (child2 == 0) {
        printf("Child 2 running\n");
        return 20;
    }

    // Parent waits specifically for Child 2
    waitpid(child2, &status, 0);

    if (WIFEXITED(status)) {
        printf("Child 2 exit status: %d\n", WEXITSTATUS(status));
    }

    printf("Parent continues\n");

    return 0;
}
