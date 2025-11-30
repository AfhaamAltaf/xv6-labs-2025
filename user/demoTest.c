#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main() {
    printf("=== PURE DEMOTION TEST ===\n");
    printf("No yields - just CPU work to trigger timer demotions\n\n");
    
    if(fork() == 0) {
        // Child process - pure CPU work, no yields
        printf("PID %d: Starting pure CPU work\n", getpid());
        printf("Should show: Q0 -> Q1 -> Q2 -> Q3 progression\n\n");
        
        for(long i = 0; i < 200000000; i++) {
            if(i % 50000000 == 0) {
                printf("PID %d: Progress %ld/200000000\n", getpid(), i);
            }
            asm volatile("");
        }
        
        printf("PID %d: CPU work complete\n", getpid());
        exit(0);
    }
    
    wait(0);
    printf("\n=== DEMOTION TEST COMPLETE ===\n");
    exit(0);
}
