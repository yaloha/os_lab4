#ifndef REGION_H
#define REGION_H

#include <semaphore.h>
#include <stddef.h>

#include "common.h"

#define SEM_FULL  "/lab4_full"
#define SEM_EMPTY "/lab4_empty"

typedef struct {
    int len;
    char data[BUF_SIZE];
} slot_t;

typedef struct {
    int fd;
    size_t size;
    char *addr;
    sem_t *full;
    sem_t *empty;
    char *full_n;
    char *empty_n;
} region_t;

region_t *region_create(const char *path, size_t size, const char *full_n, const char *empty_n);
region_t *region_attach(const char *path, size_t size, const char *full_n, const char *empty_n);
void region_detach(region_t *r);
void region_destroy(region_t *r);

#endif
