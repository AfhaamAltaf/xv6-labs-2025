#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void cpu_bound() {
    printf("CPU[%d]: Starting CPU-intensive work\n", getpid());
    for(long i = 0; i < 100000000; i++) {
        if(i % 25000000 == 0) {
            printf("CPU[%d]: Progress %ld\n", getpid(), i);
        }
    }
    printf("CPU[%d]: CPU work complete\n", getpid());
}

void io_bound() {
    printf("IO[%d]: Starting I/O-simulated work\n", getpid());
    for(int i = 0; i < 15; i++) {
        printf("IO[%d]: Step %d (frequent prints = I/O-like)\n", getpid(), i);
        // Small work between prints to simulate I/O
        for(int j = 0; j < 2000; j++) {
            asm volatile("");
        }
    }
    printf("IO[%d]: I/O work complete\n", getpid());
}

int main() {
    printf("=== CPU vs I/O FAIRNESS TEST ===\n");
    
    int cpu_pid = fork();
    if(cpu_pid == 0) {
        cpu_bound();
        exit(0);
    }
    
    int io_pid = fork();
    if(io_pid == 0) {
        io_bound();
        exit(0);
    }
    
    wait(0);
    wait(0);
    printf("=== FAIRNESS TEST COMPLETE ===\n");
    exit(0);
}
