#include <stdio.h>
#include <unistd.h>

int main(){
	pid_t pid = fork();
	if(pid > 0){
		printf("I am a parent process\n");
		printf("My pid = %d\n", getpid());
	}
	else if(pid == 0){
		printf("I am a child Process pid = %d\n", getpid());
		printf("My parent pid = %d\n", getppid());
	}
	else{
		printf("fork failed");
	}
	return 0;
}
