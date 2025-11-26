#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void cpu_bound() {
    printf("CPU-bound %d: Starting long computation\n", getpid());
    for(long i = 0; i < 50000000; i++) {
        if(i % 10000000 == 0) {
            printf("CPU-bound %d: Progress %ld\n", getpid(), i);
        }
        asm volatile("");
    }
    printf("CPU-bound %d: Finished\n", getpid());
}

void io_bound() {
    printf("I/O-bound %d: Starting\n", getpid());
    for(int i = 0; i < 10; i++) {
        printf("I/O-bound %d: Working %d\n", getpid(), i);
        for(int j = 0; j < 10000; j++) {
            asm volatile("");
        }
    }
    printf("I/O-bound %d: Finished\n", getpid());
}

int main() {
    printf("=== REAL MLFQ TEST ===\n");
    
    // Start I/O-bound process
    int io_pid = fork();
    if(io_pid == 0) {
        io_bound();
        exit(0);
    }
    
    // Start CPU-bound process  
    int cpu_pid = fork();
    if(cpu_pid == 0) {
        cpu_bound();
        exit(0);
    }
    
    wait(0);
    wait(0);
    printf("=== TEST COMPLETE ===\n");
    exit(0);
}
