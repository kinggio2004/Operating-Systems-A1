#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    char *filename = NULL;
    int buffer_size = 4096;
    int opt;

    while ((opt = getopt(argc, argv, "f:b:")) != -1) {
        switch (opt) {
            case 'f' : filename = optarg; break;
            case 'b' : buffer_size = atoi(optarg); break;
            default: exit(EXIT_FAILURE);
        }
    }

    int fd = filename ? open(filename, O_RDONLY) : STDIN_FILENO;
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    char *buffer = malloc(buffer_size);
    ssize_t bytes_read;

    while ((bytes_read = read(fd, buffer, buffer_size)) > 0) {
        write(STDOUT_FILENO, buffer, bytes_read);
    }

    free(buffer);
    if (filename) close(fd);
    return 0;
 }














