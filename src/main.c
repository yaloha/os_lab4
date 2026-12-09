#include "common.h"
#include <unistd.h>
#include "region.h"

int main(void) {
    const char *msg = "Hello, world!";
    size_t msg_len = strlen(msg);

    printf("process up (PID: %d)\n", getpid());
    region_t* r = region_create("files/region.bin", sizeof(slot_t), SEM_FULL, SEM_EMPTY);
    slot_t *slot = (slot_t *)r->addr;
    slot->len = (int)msg_len;
    memcpy(slot->data, msg, msg_len);

    printf("read back: %.*s\n", slot->len, slot->data);

    sem_post(r->full);
    sem_wait(r->full);

    region_destroy(r);
    return 0;
}
