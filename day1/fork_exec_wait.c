#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int status;

    pid = fork();

    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    }

    if (pid == 0) {
        // Child
        printf("Child: executing ls\n");

        execlp("ls", "ls", NULL);

        // This executes only if exec fails
        printf("exec failed\n");
        return 1;
    }

    // Parent
    printf("Parent: waiting for child\n");

    waitpid(pid, &status, 0);

    if (WIFEXITED(status)) {
        printf("Child finished with status: %d\n",
               WEXITSTATUS(status));
    }

    printf("Parent continues\n");

    return 0;
}
