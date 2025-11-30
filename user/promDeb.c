#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main() {
    printf("MASSIVE[%d]: Pure continuous CPU - no sleeps\n", getpid());
    
    // One massive continuous block - no breaks at all
    for(long i = 0; i < 1000000000; i++) {
        if(i % 100000000 == 0) {
            printf("MASSIVE[%d]: At %ld\n", getpid(), i);
        }
        asm volatile("");
    }
    
    printf("MASSIVE[%d]: Complete\n", getpid());
    exit(0);
}
