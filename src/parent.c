#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <region.h>
#include "../include/common.h"

void write_slot(region_t* r, const void *buf, size_t count) {
    slot_t* slot = (slot_t *) r->addr;
    sem_wait(r->empty);
    slot->len = count;
    memcpy(slot->data, buf, count);
    sem_post(r->full);
}

static void read_files(char *buf, size_t size, const char *str) {
    fprintf(stderr, "%s", str);
    if (fgets(buf, size, stdin) == NULL) {
        fprintf(stderr, "Error reading filename\n");
        exit(1);
    }
    buf[strcspn(buf, "\r\n")] = '\0';
    if (buf[0] == '\0') {
        fprintf(stderr, "Empty filename\n");
        exit(1);
    }
}

int main(int argc, char *argv[]) {

    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        exit(1);
    }

    char file1[BUF_SIZE];
    char file2[BUF_SIZE];
    FILE *input_fp = NULL;

    if (argc == 4) {
        strncpy(file1, argv[1], sizeof(file1) - 1);
        file1[sizeof(file1) - 1] = '\0';

        strncpy(file2, argv[2], sizeof(file2) - 1);
        file2[sizeof(file2) - 1] = '\0';

        input_fp = fopen(argv[3], "r");
        if (input_fp == NULL) {
            perror("fopen");
            exit(1);
        }
    } else if (argc == 1) {
        read_files(file1, sizeof(file1), "enter 1st child file: ");
        read_files(file2, sizeof(file2), "enter 2nd child file: ");
        input_fp = stdin;
    } else {
        fprintf(stderr, "usage:\n  mode 1: %s <file1> <file2> <input-file>\n  mode 2: %s\n", argv[0], argv[0]);
        exit(1);
    }

    const char* path_odd = "files/odd.bin";
    const char* f_odd = "/odd_full";
    const char* e_odd = "/odd_empty";

    const char* path_even = "files/even.bin";
    const char* f_even = "/even_full";
    const char* e_even = "/even_empty";

    region_t* r_odd = region_create(path_odd, sizeof(slot_t), f_odd, e_odd);

    region_t* r_even = region_create(path_even, sizeof(slot_t), f_even, e_even);

    pid_t pid1 = Fork();
    if (pid1 == 0) {
        execlp("./build/child", "child", file1, path_odd, f_odd, e_odd, (char *)NULL);
        perror("execlp");
        exit(1);
    }

    pid_t pid2 = Fork();
    if (pid2 == 0) {
        execlp("./build/child", "child", file2, path_even, f_even, e_even, (char *)NULL);
        perror("execlp");
        exit(1);
    }

    char *line = NULL;
    size_t cap = 0;
    int cnt = 0;
    ssize_t nread;

    fprintf(stderr, "parent: %d -> child1=%d, child2=%d\n", getpid(), pid1, pid2);

    while ((nread = getline(&line, &cap, input_fp)) != -1) {
        ++cnt;
        if (cnt % 2 != 0) {
            write_slot(r_odd, line, (size_t)nread);
        } else {
            write_slot(r_even, line, (size_t)nread);
        }
    }
    free(line);

    if (ferror(input_fp)) {
        perror("fgets");
        exit(1);
    }

    if (input_fp != stdin) {
        fclose(input_fp);
    }

    sem_wait(r_odd->empty);
    ((slot_t *)r_odd->addr)->len = -1;
    sem_post(r_odd->full);

    sem_wait(r_even->empty);
    ((slot_t *)r_even->addr)->len = -1;
    sem_post(r_even->full);

    Waitforpid(pid1);
    Waitforpid(pid2);

    region_destroy(r_odd);
    region_destroy(r_even);
    return 0;
}
