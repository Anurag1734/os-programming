#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int status;

    pid_t pid = fork();

    if (pid < 0) {
        printf("fork failed\n");
    }
    else if (pid == 0) {
        printf("child running\n");
        return 42;
    }
    else {
        wait(&status);

        if (WIFEXITED(status)) {
            printf("Child exit status: %d\n", WEXITSTATUS(status));
        }

        printf("parent continues\n");
    }

    return 0;
}
