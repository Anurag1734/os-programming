#include <stdio.h>
#include <unistd.h>

int main() {
    char buffer[100];

    read(STDIN_FILENO, buffer, sizeof(buffer));

    printf("Child program received: %s\n", buffer);

    return 0;
}
