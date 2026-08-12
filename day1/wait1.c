#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
	pid_t pid = fork();
	if(pid < 0){
		printf("fork failed");
	}
	else if(pid == 0){
		printf("child running\n");
	}
	else{
		wait(NULL);
		printf("parent continues\n");
	}
	return 0;
}
