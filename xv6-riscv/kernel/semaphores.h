#ifndef SEMAPHORES_H
#define SEMAPHORES_H
#include "stdbool.h"
#include "spinlock.h"

#define MAX_SEMAPHORES 128

struct semaphore {
  int value;
  bool in_use;
  struct spinlock lock;
};

extern struct semaphore semaphores[MAX_SEMAPHORES]; 
// Each semaphore has a "name" that identifies it with the kernel; in our case, 
// the names are integer numbers between 0 and a maximum limit. 
// Maximum limit = 128

void semaphores_init();

#endif 
