#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void io_promotion_test() {
    printf("IO[%d]: Testing promotion - should yield frequently\n", getpid());
    
    for(int i = 0; i < 8; i++) {
        printf("IO[%d]: Step %d - yielding (should promote)\n", getpid(), i);
        // Frequent yields to simulate I/O
        for(int j = 0; j < 1000; j++) {
            asm volatile(""); // Tiny work
        }
    }
    printf("IO[%d]: Promotion test complete\n", getpid());
}

void cpu_contrast() {
    printf("CPU[%d]: Contrast - should get demoted\n", getpid());
    for(long i = 0; i < 50000000; i++) {
        asm volatile("");
    }
    printf("CPU[%d]: CPU work done\n", getpid());
}

int main() {
    printf("=== PROMOTION TEST ===\n");
    printf("I/O process should maintain high priority\n");
    printf("CPU process should get demoted\n\n");
    
    if(fork() == 0) {
        io_promotion_test();
        exit(0);
    }
    
    if(fork() == 0) {
        cpu_contrast();
        exit(0);
    }
    
    wait(0);
    wait(0);
    printf("=== PROMOTION TEST COMPLETE ===\n");
    exit(0);
}
