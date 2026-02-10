#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int opt, verbose = 0, max_lines = -1;
    int line_count = 0, char_count = 0;
    char ch;

    while ((opt = getopt(argc, argv, "n:v")) != -1) {
        switch (opt) {
            case 'n': max_lines = atoi(optarg); break;
            case 'v': verbose = 1; break;
        }
    }

    while (read(STDIN_FILENO, &ch, 1) > 0) {
        char_count++;

        if (verbose) {
            putchar(ch);
            fflush(stdout);
        }

        if (ch == '\n') {
            line_count++;
            if (max_lines != -1 && line_count >= max_lines) break;
        }
     }

     fprintf(stderr, "\n[Stats] Lines: %d, Chars: %d\n", line_count, char_count);

     return 0;
 }












