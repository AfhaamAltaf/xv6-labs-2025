#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void force_demotion() {
    printf("DEMO[%d]: Starting - should use full quanta and get demoted\n", getpid());
    // Very long CPU burst to use multiple quanta
    for(long i = 0; i < 200000000; i++) {
        asm volatile("");
    }
    printf("DEMO[%d]: Finished\n", getpid());
}

int main() {
    printf("=== MLFQ QUANTUM TEST ===\n");
    
    if(fork() == 0) {
        force_demotion();
        exit(0);
    }
    
    wait(0);
    printf("=== TEST COMPLETE ===\n");
    exit(0);
}
