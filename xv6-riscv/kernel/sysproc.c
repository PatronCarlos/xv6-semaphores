#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "semaphores.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return wait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int n;

  argint(0, &n);
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

uint64 
sys_sem_open(void)
{
  int sem, value;
  argint(0, &sem);
  argint(1, &value);

  if (sem < 0 || value < 0 || sem >= MAX_SEMAPHORES) {
    return -1;
  }

  acquire(&semaphores[sem].lock); 
  // Attempts to acquire the lock of the semaphore at position sem.
  // This prevents other processes from working with that semaphore while sem_open is using it.

  if (semaphores[sem].in_use) { // If it was already in use, return error.
    release(&semaphores[sem].lock);
    return -1;
  } 

  semaphores[sem].in_use = true; // Activates the semaphore so it can be modified by sem_up and sem_down.
  semaphores[sem].value = value;
  release(&semaphores[sem].lock); // Releases the lock, allowing other programs to use it.
  
  return 0;
}

uint64 
sys_sem_close(void)
{  
  // Frees the resources associated with a semaphore.
  // Pass the user-level function argument to kernel level, which is the semaphore ID.
   int sem;
  argint(0, &sem);
  // Verify that the semaphore is valid.
  if (sem < 0 || sem >= MAX_SEMAPHORES) {
  	printf("ERROR: Invalid semaphore. Please ensure that the process ID is correct.\n");
  	return -1;
  }
  // Acquire the lock to protect access to the semaphore structure.
  acquire(&(semaphores[sem].lock));
  // Verify that the semaphore can be freed in the correct way.
  semaphores[sem].value = 0u;
  semaphores[sem].in_use = 0u;
  if (semaphores[sem].value != semaphores[sem].in_use) {
  	printf("ERROR: Could not free the semaphore as expected. Please verify that it is at its initial value.\n");
  	release(&(semaphores[sem].lock));
  	return -1;
  }
  
  release(&(semaphores[sem].lock)); // Release the lock.
  return 0; // Semaphore closed successfully.
}

uint64 
sys_sem_up(void)
{
  int sem;
  argint(0, &sem);
  
  if (sem < 0 || sem >= MAX_SEMAPHORES) { // Ensure that the semaphore is valid.
    return -1;  // Error code if the semaphore is not valid.
  }

  acquire(&semaphores[sem].lock); // Acquire the semaphore's lock.
  semaphores[sem].value++; // Increment the semaphore.
  
  if (semaphores[sem].value > 0) { // Check if any processes need to be awakened.
    wakeup(&semaphores[sem]);  // Unblock processes that are waiting.
  }

  release(&semaphores[sem].lock); // Release the lock.

  return 0;
}

uint64 
sys_sem_down(void)
{
  int sem;
  argint(0, &sem);

  if (sem < 0 || sem >= MAX_SEMAPHORES) {
    return -1;
  }

  acquire(&semaphores[sem].lock); 

  if(semaphores[sem].value < 0) { //
    release(&semaphores[sem].lock);
    return -1;
  }

  // By convention: 0 indicates that this semaphore is shared among threads of the same process.
  while(semaphores[sem].value == 0) {
    sleep(&semaphores[sem], &semaphores[sem].lock); // Blocks the process until the semaphore is free.
  }
  semaphores[sem].value--; // sem_down when the semaphore is free.

  release(&semaphores[sem].lock);

  return 0;
}