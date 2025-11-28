#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void long_cpu_work() {
    printf("LONG[%d]: Starting very long CPU work\n", getpid());
    for(long i = 0; i < 200000000; i++) {
        if(i % 50000000 == 0) {
            printf("LONG[%d]: Progress %ld (should get boosted eventually)\n", getpid(), i);
        }
    }
    printf("LONG[%d]: Finished\n", getpid());
}

void interactive_process() {
    printf("INTER[%d]: Interactive process starting\n", getpid());
    for(int i = 0; i < 20; i++) {
        printf("INTER[%d]: Quick task %d\n", getpid(), i);
        for(int j = 0; j < 2000; j++) {
            asm volatile("");
        }
    }
    printf("INTER[%d]: Done\n", getpid());
}

int main() {
    printf("=== STARVATION PREVENTION TEST ===\n");
    printf("Long CPU process should get priority boost after 1000 ticks\n");
    printf("Watch for MLFQ boost messages in kernel output\n\n");
    
    // Start long CPU process first (should get demoted then boosted)
    if(fork() == 0) {
        long_cpu_work();
        exit(0);
    }
    
    // Start interactive process
    if(fork() == 0) {
        interactive_process();
        exit(0);
    }
    
    wait(0);
    wait(0);
    printf("=== STARVATION TEST COMPLETE ===\n");
    exit(0);
}
