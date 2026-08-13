#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main() {
    int pipe1[2];  // Parent → Child
    int pipe2[2];  // Child → Parent

    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        printf("Pipe creation failed\n");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    }

    if(pid == 0){
	close(pipe1[1]);
	close(pipe2[0]);

	char question[100];
	read(pipe1[0], question, sizeof(question));

	printf("child received %s\n", question);

	char answer[] = "30";

	write(pipe2[1], answer, sizeof(answer));

	close(pipe1[0]);
	close(pipe2[1]);
    }

    else{
	close(pipe1[0]);
	close(pipe2[1]);

	char question[] = "what is 10 + 20";
	write(pipe1[1], question, sizeof(question));

	char answer[10];
	read(pipe2[0], answer, sizeof(answer));

	printf("parent received %s\n", answer);
	close(pipe1[1]);
	close(pipe2[0]);
    }
    return 0;
}
