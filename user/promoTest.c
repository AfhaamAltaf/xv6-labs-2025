#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main() {
    printf("=== DEMOTE THEN PROMOTE TEST ===\n");
    
    if(fork() == 0) {
        // Child process
        printf("PID %d: Starting test\n", getpid());
        
        // Phase 1: Get demoted 3 times
        printf("PID %d: Phase 1 - Getting demoted...\n", getpid());
        for(int i = 0; i < 3; i++) {
            // Do lots of work to use full quantum
            for(long j = 0; j < 10000000; j++) {
                asm volatile("");
            }
            printf("PID %d: Work batch %d done\n", getpid(), i + 1);
        }
        
        // Phase 2: Try to get promoted  
        printf("PID %d: Phase 2 - Trying to get promoted...\n", getpid());
        for(int i = 0; i < 3; i++) {
            // Do tiny work then yield
            for(int j = 0; j < 100; j++) {
                asm volatile("");
            }
            yield();
            printf("PID %d: Quick yield %d\n", getpid(), i + 1);
        }
        
        printf("PID %d: Test complete\n", getpid());
        exit(0);
    }
    
    wait(0);
    printf("=== TEST COMPLETE ===\n");
    exit(0);
}
