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
//argint: indice primero y luego puntero a variable int. 0 es indice de sem, 1 de value.

  if (sem < 0 || value < 0 ||sem >= MAX_SEMAPHORES) {
    return -1;
  }

  acquire(&semaphores[sem].lock); 
  //Busca obtener el lock del semaforo en posición sem.
  //Esto impide que otros procesos trabajen con ese semáforo mientras sem_open lo use.

  if (semaphores[sem].in_use) { //si ya estaba en uso, devuelve error.
    release(&semaphores[sem].lock);
    return -1;
  } 

  semaphores[sem].in_use = true; //Activa el semáforo para que pueda ser modificado por sem_up y sem_down
  semaphores[sem].value = value;
  release(&semaphores[sem].lock); //libera el lock, así lo pueden usar otros programas.

  return 0;
}


uint64 
sys_sem_close(void)
{  
	/*
		Libera los recursos asociados a un semáforo
	*/
	// Paso el argumento de la función de nivel de usuario a nivel de kernel, que es el ID del proceso.
  int sem;
	argint(0, &sem);

	// Verifico que el semáforo sea válido
	if (sem < 0 || sem >= MAX_SEMAPHORES) {
		printf("Error: Semáforo inválido. Por favor, asegurese de que el ID del proceso sea el correcto.\n");
		return -1;
	}
	// Adquiero el lock para proteger el acceso a la estructura del semáforo
	acquire(&(semaphores[sem].lock));
	// Verifico que el semáforo se puede liberar de la fora correcta
	semaphores[sem].value = 0u;
	semaphores[sem].in_use = 0u;
	if (semaphores[sem].value != semaphores[sem].in_use) {
		printf("Error: No se pudo liberar el Semáforo de la forma esperada. Por favor, verifique que se encuentre en su valor inicial.\n");
		release(&(semaphores[sem].lock));
		return -1;
	}
	
	//Libreo el Lock
	release(&(semaphores[sem].lock));

	return 0; // Semáforo cerrado con éxito

}


uint64 
sys_sem_up(void)
{
  int sem;
  argint(0, &sem);

  
  if (sem < 0 || sem >= MAX_SEMAPHORES) { // Asegurar si el semáforo es válido
    return -1;  // Código de error si el semáforo no es válido
  }

  acquire(&semaphores[sem].lock); // Adquiero el lock del semáforo

  semaphores[sem].value++; // Incremento el semáforo
  
  if (semaphores[sem].value > 0) { // compurebo si hay que despertar procesos
    wakeup(&semaphores[sem]);  // Desbloquear procesos que están esperando
  }

  release(&semaphores[sem].lock); // Libero el lock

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

  // Por convención: 0 indica que ese semaforo es compartido entre los hilos del mismo proceso.
  while(semaphores[sem].value == 0) {
    sleep(&semaphores[sem], &semaphores[sem].lock); // Bloquea el proceso hasta que el semaforo está libre B
  }
  semaphores[sem].value--; // sem_down cuando el semáforo está libre.

  release(&semaphores[sem].lock);

  return 0;
}
