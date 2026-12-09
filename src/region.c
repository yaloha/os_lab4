#define _POSIX_C_SOURCE 200809L
#include "region.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

region_t *region_create(const char *path, size_t size, const char *full_n, const char *empty_n) {
    unlink(path);
    sem_unlink(full_n);
    sem_unlink(empty_n);

    region_t *r = (region_t *)malloc(sizeof(region_t));
    if (r == NULL) {
        perror("malloc");
        return NULL;
    }

    r->size = size;
    r->fd = open(path, O_CREAT | O_RDWR, 0600);
    if (r->fd == -1) {
        perror("open");
        goto e_alloc;
    }

    const int e = ftruncate(r->fd, r->size);
    if (e == -1) {
        perror("ftruncate");
        goto e_fd;
    }

    void *p = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, r->fd, 0);
    if (p == MAP_FAILED) {
        perror("mmap");
        goto e_fd;
    }
    r->addr = p;

    r->full_n = strdup(full_n);
    r->empty_n = strdup(empty_n);
    r->full = sem_open(full_n, O_CREAT, 0600, 0);
    if (r->full == SEM_FAILED) {
        perror("sem_f_open");
        goto e_mmap;
    }
    r->empty = sem_open(empty_n, O_CREAT , 0600, 1);
    if (r->empty == SEM_FAILED) {
        perror("sem_e_open");
        goto e_sem_full;
    }
    return r;

    e_sem_full:
        sem_close(r->full);
        sem_unlink(full_n);
    e_mmap:
        munmap(r->addr, r->size);
        free(r->full_n);
        free(r->empty_n);
    e_fd:
        close(r->fd);
        unlink(path);
    e_alloc:
        free(r);
        return NULL;
}

region_t *region_attach(const char *path, size_t size, const char *full_n, const char *empty_n) {
    region_t *r = (region_t *)malloc(sizeof(region_t));
    if (r == NULL) {
        perror("malloc");
        return NULL;
    }

    r->size = size;
    r->fd = open(path, O_RDWR, 0600);
    if (r->fd == -1) {
        perror("open");
        goto e_alloc;
    }

    void *p = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, r->fd, 0);
    if (p == MAP_FAILED) {
        perror("mmap");
        goto e_fd;
    }
    r->addr = p;

    r->full_n = strdup(full_n);
    r->empty_n = strdup(empty_n);
    r->full = sem_open(full_n, 0);
    if (r->full == SEM_FAILED) {
        perror("sem_f_open");
        goto e_mmap;
    }
    r->empty = sem_open(empty_n, 0);
    if (r->empty == SEM_FAILED) {
        perror("sem_e_open");
        goto e_sem_full;
    }
    return r;

    e_sem_full:
        sem_close(r->full);
    e_mmap:
        munmap(r->addr, r->size);
        free(r->full_n);
        free(r->empty_n);
    e_fd:
        close(r->fd);
    e_alloc:
        free(r);
        return NULL;
}

void region_detach(region_t *r) {
    int res = munmap(r->addr, r->size);
    if (res == -1) {
        perror("munmap");
    }

    res = close(r->fd);
    if (res == -1) {
        perror("close");
    }

    res = sem_close(r->full);
    if (res == -1) {
        perror("sem_close");
    }

    res = sem_close(r->empty);
    if (res == -1) {
        perror("sem_close");
    }

    free(r->full_n);
    free(r->empty_n);
    free(r);
}

void region_destroy(region_t *r) {
    int res = sem_unlink(r->full_n);
    if (res == -1) {
        perror("sem_unlink");
    }

    res = sem_unlink(r->empty_n);
    if (res == -1) {
        perror("sem_unlink");
    }

    region_detach(r);
}