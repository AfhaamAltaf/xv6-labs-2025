#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main() {
    printf("=== TRUE I/O TEST ===\n");
    printf("Many quick yields - should promote\n\n");
    
    if(fork() == 0) {
        for(int i = 0; i < 10; i++) {
            printf("I/O[%d]: Quick work %d\n", getpid(), i);
            for(int j = 0; j < 100; j++) {  // Very little work
                asm volatile("");
            }
            yield();  // Should promote after 3+ yields
        }
        exit(0);
    }
    
    wait(0);
    printf("=== I/O TEST COMPLETE ===\n");
    exit(0);
}
