#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>


int main() {
    int fd[2];
    char buffer[100];

    if(pipe(fd) == -1){
        printf("pipe creation failed\n");
        return 1;
    }

    pid_t pid = fork();

    if(pid < 0){
        printf("Fork Failed\n");
    }

    else  if(pid >  0){
	close(fd[0]);
        char message[] = "Hello World\n";

        write(fd[1], message, sizeof(message));
	close(fd[1]);

        printf("parent sent %s\n", message);
    }

    else{
	close(fd[1]);
        read(fd[0], buffer, sizeof(buffer));
	close(fd[0]);
        printf("child received %s\n", buffer);
    }

    return 0;
}
