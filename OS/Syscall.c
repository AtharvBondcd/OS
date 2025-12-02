#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int fd;
    char buffer[100];

    printf("Parent Process PID = %d\n", getpid());

    pid = fork();   // ---- fork ----

    if (pid == 0) {
        // Child process
        printf("Child Process PID = %d\n", getpid());

        // ---- open ----
        fd = open("input.txt", O_RDONLY);
        if (fd < 0) {
            perror("open");
            return 1;
        }

        // ---- read ----
        int n = read(fd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("read");
            close(fd);
            return 1;
        }

        // ---- write ---- (writing to STDOUT)
        write(1, buffer, n);

        close(fd); // ---- close ----
    }
    else {
        // Parent waits for child
        wait(NULL);   // ---- wait ----
        printf("Child completed.\n");
    }

    return 0;
}
