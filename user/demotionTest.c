#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void demotion_test() {
    printf("DEMO[%d]: Pure CPU - should get demoted\n", getpid());
    
    for(long i = 0; i < 150000000; i++) {
        if(i % 30000000 == 0) {
            printf("DEMO[%d]: CPU work at %ld (watch demotions)\n", getpid(), i);
        }
    }
    printf("DEMO[%d]: Demotion test complete\n", getpid());
}

void promotion_test() {
    printf("PROMO[%d]: I/O-like - should maintain priority\n", getpid());
    
    for(int i = 0; i < 20; i++) {
        printf("PROMO[%d]: I/O step %d (frequent prints)\n", getpid(), i);
        // Very small work between prints
        for(int j = 0; j < 500; j++) {
            asm volatile("");
        }
    }
    printf("PROMO[%d]: Promotion test complete\n", getpid());
}

int main() {
    printf("=== DEMOTION vs PROMOTION TEST ===\n");
    
    int demo_pid = fork();
    if(demo_pid == 0) {
        demotion_test();
        exit(0);
    }
    
    int promo_pid = fork();
    if(promo_pid == 0) {
        promotion_test();
        exit(0);
    }
    
    wait(0);
    wait(0);
    printf("=== DEMOTION/PROMOTION TEST COMPLETE ===\n");
    exit(0);
}
