#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void quanta_test() {
    printf("QUANTA[%d]: Testing queue progression with sleep\n", getpid());
    
    // Phase 0: Should start in Q0, use full quantum, get demoted to Q1
    printf("QUANTA[%d]: === PHASE 0: Q0 -> Q1 ===\n", getpid());
    for(long i = 0; i < 10000000; i++) { asm volatile(""); }
    sleep(1); // Allow timer interrupts
    
    // Phase 1: Should be in Q1, use full quantum, get demoted to Q2
    printf("QUANTA[%d]: === PHASE 1: Q1 -> Q2 ===\n", getpid());
    for(long i = 0; i < 20000000; i++) { asm volatile(""); }
    sleep(1);
    
    // Phase 2: Should be in Q2, use full quantum, get demoted to Q3
    printf("QUANTA[%d]: === PHASE 2: Q2 -> Q3 ===\n", getpid());
    for(long i = 0; i < 40000000; i++) { asm volatile(""); }
    sleep(1);
    
    // Phase 3: Should be in Q3 (lowest queue)
    printf("QUANTA[%d]: === PHASE 3: Q3 (lowest) ===\n", getpid());
    for(long i = 0; i < 80000000; i++) { asm volatile(""); }
    
    printf("QUANTA[%d]: Queue progression test complete\n", getpid());
}

int main() {
    printf("=== QUEUE PROGRESSION TEST WITH SLEEP ===\n");
    printf("Should demonstrate: Q0 -> Q1 -> Q2 -> Q3\n\n");
    
    if(fork() == 0) {
        quanta_test();
        exit(0);
    }
    
    wait(0);
    printf("=== TEST COMPLETE ===\n");
    exit(0);
}
