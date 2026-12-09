#ifndef COMMON_H
#define COMMON_H

#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#define BUF_SIZE 4096

#define CHECK_SYS(call)                                                     \
    do {                                                                    \
        if ((call) == -1) {                                                 \
            fprintf(stderr, "[ERROR] %s:%d (%s): %s\n",                     \
                    __FILE__, __LINE__, #call, strerror(errno));            \
            exit(EXIT_FAILURE);                                             \
        }                                                                   \
    } while (0)

#define CHECK_ERR(call)                                                     \
    do {                                                                    \
        int err_code_ = (call);                                             \
        if (err_code_ != 0) {                                               \
            fprintf(stderr, "[ERROR] %s:%d (%s): %s\n",                     \
                    __FILE__, __LINE__, #call, strerror(err_code_));        \
            exit(EXIT_FAILURE);                                             \
        }                                                                   \
    } while (0)

void    Pipe(int pfds[2]);
pid_t   Fork(void);
void    Dup2(int oldfd, int newfd);
void    Close(int fd);
int     Open(const char *pathname, int flags, mode_t mode);
void    Waitforpid(pid_t pid);
ssize_t Read(int fd, void *buf, size_t count);
void    Write(int fd, const void *buf, size_t count);

#endif
