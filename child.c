#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>


int main(int argc, char *argv[]) {
    if (argc < 2) {
        const char msg[] = "usage: child <output_file>\n";
        write(2, msg, sizeof(msg) - 1);
        exit(1);
    }
    int fout = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fout < 0) {
        const char msg[] = "open file error\n";
        write(2, msg, sizeof(msg) - 1);
        exit(1);
    }
    char buffer[1024];
    int n;
    while ((n = read(0, buffer, 1024)) > 0) {
        if (buffer[0] >= 'A' && buffer[0] <= 'Z') {
            write(fout, buffer, n);
        } else {
            write(1, buffer, n);
        }
    }

    close(fout);
    return 0;
}
