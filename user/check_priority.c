#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main() {
    struct procinfo pi;
    
    if(getprocinfo(getpid(), &pi) == 0) {
        printf("Process %d: priority=%d, state=%d\n", 
               pi.pid, pi.priority, pi.state);
    }
    
    exit(0);
}
