#include <stdio.h>
#include <unistd.h>

int main(){
	fork();

	if (fork() == 0) {
    		fork();
	}

	printf("Hello\n");
	return 0;
}
