#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int fd[2];

    if (pipe(fd) == -1) {
        printf("Pipe creation failed\n");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    }

    if (pid == 0) {
        // Child

        close(fd[1]);

        // Make pipe read end become standard input
        dup2(fd[0], STDIN_FILENO);

        close(fd[0]);

        execl("./child_program", "child_program", NULL);

        printf("exec failed\n");
        return 1;
    }

    // Parent

    close(fd[0]);

    char message[] = "Hello from parent";

    write(fd[1], message, sizeof(message));

    close(fd[1]);

    int status;

    waitpid(pid, &status, 0);

    if (WIFEXITED(status)) {
        printf("Child exited with status: %d\n",
               WEXITSTATUS(status));
    }

    return 0;
}
