#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main() {
    struct procinfo pi;
    
    printf("MLFQ Monitor - Press any key to refresh, 'q' to quit\n");
    
    while(1) {
        printf("\n=== Process Queue Status ===\n");
        printf("PID\tState\tQueue\n");
        
        // Check processes 1-10
        for(int pid = 1; pid <= 10; pid++) {
            if(getprocinfo(pid, &pi) == 0) {
                const char *state;
                switch(pi.state) {
                    case 0: state = "UNUSED"; break;
                    case 1: state = "USED"; break;
                    case 2: state = "SLEEP"; break;
                    case 3: state = "RUNNABLE"; break;
                    case 4: state = "RUNNING"; break;
                    case 5: state = "ZOMBIE"; break;
                    default: state = "UNKNOWN"; break;
                }
                printf("%d\t%s\tQ%d\n", pi.pid, state, pi.priority);
            }
        }
        
        printf("\nPress any key to refresh, 'q' to quit: ");
        char c;
        read(0, &c, 1);
        if(c == 'q') break;
    }
    
    exit(0);
}
