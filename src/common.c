#include "common.h"

#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>

void Pipe(int pfds[2]) {
    if (pipe(pfds) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }
}

pid_t Fork(void) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    return pid;
}

void Dup2(int oldfd, int newfd) {
    if (dup2(oldfd, newfd) == -1) {
        perror("dup2");
        exit(EXIT_FAILURE);
    }
}

void Close(int fd) {
    if (close(fd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }
}

int Open(const char *pathname, int flags, mode_t mode) {
    int fd = open(pathname, flags, mode);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }
    return fd;
}

void Waitforpid(pid_t pid) {
    int status;
    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
        exit(EXIT_FAILURE);
    }
    if (WIFEXITED(status)) {
        int code = WEXITSTATUS(status);
        if (code != 0) {
            fprintf(stderr, "child exited with non-zero status: %d\n", code);
            exit(EXIT_FAILURE);
        }
    } else if (WIFSIGNALED(status)) {
        fprintf(stderr, "child killed with signal: %d\n", WTERMSIG(status));
        exit(EXIT_FAILURE);
    }
}

ssize_t Read(int fd, void *buf, size_t count) {
    ssize_t n;
    while ((n = read(fd, buf, count)) == -1) {
        if (errno == EINTR) {
            continue;
        }
        perror("read");
        exit(EXIT_FAILURE);
    }
    return n;
}

void Write(int fd, const void *buf, size_t count) {
    const char *ptr = (const char *)buf;
    size_t total = 0;
    while (total < count) {
        ssize_t n = write(fd, ptr + total, count - total);
        if (n == -1) {
            if (errno == EINTR) {
                continue;
            }
            if (errno == EPIPE) {
                fprintf(stderr, "write failed (child process terminated)\n");
                exit(EXIT_FAILURE);
            }
            perror("write");
            exit(EXIT_FAILURE);
        }
        total += (size_t)n;
    }
}
