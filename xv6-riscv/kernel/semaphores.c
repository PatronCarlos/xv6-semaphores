#include "semaphores.h"
#include "spinlock.h"
#include <stdio.h>

struct semaphore semaphores[MAX_SEMAPHORES]; 

void semaphores_init()
{
  for(unsigned int i = 0u; i < MAX_SEMAPHORES; i++) {
    semaphores[i].value = 0;
    semaphores[i].in_use = false;
    initlock(&semaphores[i].lock, "semaphore");
  }
}