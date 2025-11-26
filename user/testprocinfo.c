#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  struct procinfo pi;
  int pid = getpid();

  if(getprocinfo(pid, &pi) < 0){
    printf("getprocinfo failed\n");
    exit(1);
  }

  printf("PROCESS INFORMATION:\n");
  printf("PID=%d \nSTATE=%d\n", pi.pid, pi.state);

  // Test with state names for better readability
  const char *state_name;
  switch(pi.state) {
    case 0: state_name = "UNUSED"; break;
    case 1: state_name = "USED"; break;
    case 2: state_name = "SLEEPING"; break;
    case 3: state_name = "RUNNABLE"; break;
    case 4: state_name = "RUNNING"; break;
    case 5: state_name = "ZOMBIE"; break;
    default: state_name = "UNKNOWN"; break;
  }
  
  printf("Process %d is in state: %s\n", pi.pid, state_name);

  exit(0);
}
