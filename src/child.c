#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <region.h>
#include "common.h"

void reverse_line(char *s) {
    size_t len = strlen(s);

    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        len--;
    }

    for (size_t i = 0; i < len / 2; i++) {
        char t = s[i];
        s[i] = s[len - 1 - i];
        s[len - 1 - i] = t;
    }
}

int main(int argc, char *argv[]) {
    pid_t ppid = getppid();
    if (argc < 5) {
        fprintf(stderr, "Usage: %s <out_file> <path> <full_sem> <empty_sem>\n", argv[0]);
        return 1;
    }

    const char *out_file  = argv[1];
    const char *path  = argv[2];
    const char *full_sem  = argv[3];
    const char *empty_sem = argv[4];

    region_t *r = region_attach(path, sizeof(slot_t), full_sem, empty_sem);
    if (!r) {
        return 1;
    }

    int f = Open(out_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    slot_t *slot = (slot_t *) r->addr;

    int cnt = 0;
    char buf[BUF_SIZE];

    for (;;) {
        sem_wait(r->full);
        if (slot->len < 0) {
            sem_post(r->empty);
            break;
        }

        size_t n = (size_t)slot->len;
        memcpy(buf, slot->data, n);
        buf[n] = '\0';
        reverse_line(buf);

        Write(f, buf, n);
        sem_post(r->empty);
        ++cnt;
    }

    fprintf(stderr, "child: pid=%d, lines=%d -> parent=%d\n", getpid(), cnt, ppid);

    Close(f);
    region_detach(r);
    return 0;
}