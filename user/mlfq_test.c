#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// CPU-intensive work
void cpu_work() {
    for(long i = 0; i < 10000000; i++) {
        asm volatile(""); // prevent optimization
    }
}

// I/O intensive work (simulated with prints)
void io_work() {
    for(int i = 0; i < 5; i++) {
        // Simulate I/O by doing some work then yielding
        for(int j = 0; j < 10000; j++) {
            asm volatile("");
        }
        printf("I/O process %d: iteration %d\n", getpid(), i);
    }
}

int main() {
    printf("MLFQ Behavior Test - PID: %d\n", getpid());
    
    int cpu_pid = fork();
    if(cpu_pid == 0) {
        printf("CPU-bound process %d starting\n", getpid());
        cpu_work();
        printf("CPU-bound process %d finished\n", getpid());
        exit(0);
    }
    
    int io_pid = fork();
    if(io_pid == 0) {
        printf("I/O-bound process %d starting\n", getpid());
        io_work();
        printf("I/O-bound process %d finished\n", getpid());
        exit(0);
    }
    
    // Parent waits for both children
    wait(0);
    wait(0);
    printf("MLFQ test completed\n");
    exit(0);
}
