#ifndef SEMAPHORES_H
#define SEMAPHORES_H

#include "spinlock.h"

#define MAX_SEMAPHORES 128

typedef enum  { false, true } bool; 

struct semaphore {
  int value;
  bool in_use;
  struct spinlock lock;
};

struct semaphore semaphores[MAX_SEMAPHORES]; 
/*Cada semáforo tiene un "nombre" que lo identifica con el kernel, en nuestro caso
los nombres son números enteros entre 0 y un límite máximo. 
Limite máximo=128*/


int sem_open(int sem, int value);
int sem_close(int sem);
int sem_up(int sem);
int sem_down(int sem);

#endif SEMAPHORES_H