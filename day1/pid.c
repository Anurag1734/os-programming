#include <stdio.h>
#include <unistd.h>

int main(){
	printf("My pid %d\n", getpid());
	printf("My parent pid %d\n", getppid());
	return 0;
}

