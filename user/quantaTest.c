#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// CPU-based delay function
void cpu_delay(long iterations) {
    for(long i = 0; i < iterations; i++) {
        asm volatile("");
    }
}

void quanta_test() {
    printf("QUANTA[%d]: Testing queue progression\n", getpid());
    
    // Phase 0: Q0 -> Q1
    printf("QUANTA[%d]: === PHASE 0: Q0 -> Q1 ===\n", getpid());
    for(long i = 0; i < 15000000; i++) { 
        asm volatile("");
        if(i % 5000000 == 0) yield(); // Less frequent yields
    }
    printf("Phase 0 complete - should be in Q1 now\n");
    
    // Phase 1: Q1 -> Q2  
    printf("QUANTA[%d]: === PHASE 1: Q1 -> Q2 ===\n", getpid());
    for(long i = 0; i < 20000000; i++) { 
        asm volatile("");
        if(i % 8000000 == 0) yield(); // Even less frequent
    }
    printf("Phase 1 complete - should be in Q2 now\n");
    
    // Phase 2: Q2 -> Q3
    printf("QUANTA[%d]: === PHASE 2: Q2 -> Q3 ===\n", getpid());
    for(long i = 0; i < 30000000; i++) { 
        asm volatile("");
        if(i % 15000000 == 0) yield(); // Very infrequent yields
    }
    printf("Phase 2 complete - should be in Q3 now\n");
    
    printf("QUANTA[%d]: Queue progression test complete\n", getpid());
}

int main() {
    printf("=== QUEUE PROGRESSION TEST ===\n");
    printf("Testing: Q0=1tick, Q1=1tick, Q2=2ticks, Q3=4ticks\n");
    printf("Expected progression: Q0 -> Q1 -> Q2 -> Q3\n\n");
    
    if(fork() == 0) {
        quanta_test();
        exit(0);
    }
    
    wait(0);
    printf("\n=== QUANTA TEST COMPLETE ===\n");
    printf("Should have demonstrated: Q0 -> Q1 -> Q2 -> Q3\n");
    exit(0);
}
