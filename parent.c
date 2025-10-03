#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    int pipe1[2];
    int pipe2[2];
    pid_t pid;
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        const char msg[] = "pipe error\n";
        write(2, msg, sizeof(msg) - 1);
        exit(1);
    }
    char filename[256];
    int len = read(0, filename, sizeof(filename) - 1);
    if (len <= 0) {
        exit(1);
    }
    filename[len - 1] = '\0';
    pid = fork();
    if (pid < 0) {
        const char msg[] = "fork error\n";
        write(2, msg, sizeof(msg) - 1);
        exit(1);
    } else if (pid == 0) {
        close(pipe1[1]);
        dup2(pipe1[0], 0);
        close(pipe1[0]);
        close(pipe2[0]);
        dup2(pipe2[1], 1);
        close(pipe2[1]);
        execl("./child", "child", filename, NULL);
        const char msg[] = " I'm a child error\n";
        write(2, msg, sizeof(msg) - 1);
        exit(1);
    } else {
        close(pipe1[0]);
        close(pipe2[1]);
        char buffer[1024];
        while (1) {
            int n = read(0, buffer, 1024);
            if ((n == 1 && buffer[0] == '\n')|| (n <= 0)) {
                break;
            }
            write(pipe1[1], buffer, n);
        }
        close(pipe1[1]);
        int n;
        while ((n = read(pipe2[0], buffer, 1024)) > 0) {
            write(1, "Not avaible: \n", 14);
            write(1, buffer, n);
        }
        close(pipe2[0]);
        wait(NULL);
    }
    return 0;
}
