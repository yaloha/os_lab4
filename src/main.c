#include "common.h"
#include <unistd.h>

int main(void) {
    printf("process up (PID: %d)\n", getpid());
    return 0;
}
