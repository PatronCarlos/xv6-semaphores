#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int rc = fork();
  int N = 23;
  int i = 0;
  int id_sem_child = 0;
  int id_sem_parent = 1;
  if(rc < 0){
    fprintf(2, "ERROR: pingpong %s failed to fork\n", argv[i]);
    exit(1);
  }
  // Init semaphores
  sem_open(id_sem_child,1);
  sem_open(id_sem_parent,0);
  if(rc == 0){  // child
    while(i < N){
      sem_down(id_sem_child); 
      printf("ping\n");
      sem_up(id_sem_parent);
      i++;
    }
    sem_close(id_sem_child);
    exit(0);
  } else {  // parent
    while(i < N){
      sem_down(id_sem_parent); 
      printf("pong\n");
      sem_up(id_sem_child);
      i++;
    }
    sem_close(id_sem_parent);
    exit(0);
    }
}