#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void cpu_bound() {
    printf("CPU[%d]: CPU-bound - should get demoted to lower queues\n", getpid());
    for(long i = 0; i < 120000000; i++) {
        if(i % 30000000 == 0) {
            printf("CPU[%d]: Progress %ld - watch for demotions\n", getpid(), i);
        }
        asm volatile("");
    }
    printf("CPU[%d]: CPU work complete\n", getpid());
}

void io_bound() {
    printf("IO[%d]: I/O-bound - should maintain high priority\n", getpid());
    for(int i = 0; i < 20; i++) {
        printf("IO[%d]: Step %d - frequent yields\n", getpid(), i);
        for(int j = 0; j < 1000; j++) {
            asm volatile("");
        }
    }
    printf("IO[%d]: I/O work complete\n", getpid());
}

int main() {
    printf("=== CPU vs I/O FAIRNESS VALIDATION ===\n");
    printf("Testing: I/O should finish first, CPU should take longer\n\n");
    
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
    printf("=== FAIRNESS VALIDATION COMPLETE ===\n");
    exit(0);
}
