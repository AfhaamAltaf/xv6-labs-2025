#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void cpu_intensive() {
    printf("CPU[%d]: Starting CPU-intensive work (should be demoted)\n", getpid());
    for(long i = 0; i < 80000000; i++) {
        if(i % 20000000 == 0) {
            printf("CPU[%d]: Still computing... %ld\n", getpid(), i);
        }
    }
    printf("CPU[%d]: CPU work complete\n", getpid());
}

void io_interactive() {
    printf("IO[%d]: Starting I/O-interactive work (should stay high priority)\n", getpid());
    for(int i = 0; i < 8; i++) {
        printf("IO[%d]: Interactive step %d\n", getpid(), i);
        // Simulate I/O by doing some work then yielding
        for(int j = 0; j < 5000; j++) {
            asm volatile("");
        }
    }
    printf("IO[%d]: Interactive work complete\n", getpid());
}

void mixed_work() {
    printf("MIX[%d]: Starting mixed CPU/I/O work\n", getpid());
    for(int i = 0; i < 4; i++) {
        printf("MIX[%d]: I/O phase %d\n", getpid(), i);
        // Short work to simulate I/O
        for(int j = 0; j < 3000; j++) {
            asm volatile("");
        }
        
        // Some CPU work
        printf("MIX[%d]: Starting CPU phase %d\n", getpid(), i);
        for(int j = 0; j < 10000000; j++) {
            asm volatile("");
        }
        printf("MIX[%d]: CPU phase %d complete\n", getpid(), i);
    }
    printf("MIX[%d]: Mixed work complete\n", getpid());
}

int main() {
    printf("\n=== MLFQ DEMONSTRATION ===\n");
    printf("Watch the MLFQ messages in kernel output\n");
    printf("CPU-bound should be demoted, I/O-bound should stay high priority\n\n");
    
    // Start different types of processes
    if(fork() == 0) { cpu_intensive(); exit(0); }
    if(fork() == 0) { io_interactive(); exit(0); }
    if(fork() == 0) { mixed_work(); exit(0); }
    
    // Wait for all children
    for(int i = 0; i < 3; i++) {
        wait(0);
    }
    
    printf("\n=== MLFQ DEMO COMPLETE ===\n");
    exit(0);
}
