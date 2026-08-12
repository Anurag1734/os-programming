#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(){
	pid_t pid = fork();
	if(pid < 0){
		printf("fork failed\n");
	}
	else if(pid == 0){
		printf("child process\n");
		execlp("ls", "ls", NULL);
		printf("exec failed\n");
	}
	else{
		printf("parent process\n");
	}
	return 0;
}
