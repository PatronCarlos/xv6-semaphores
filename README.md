# Laboratorio 2: Semáforos en XV6

## Introducción

En este laboratorio se implementó un sistema de semáforos para espacio de usuario, que sirven como mecanismo de sincronización entre procesos. Se implementarán en la versión RISC-V de XV6 (sistema operativo con fines académicos) en espacio de kernel, y deberá proveer syscalls accesibles desde espacio de usuario.

Los semáforos implementados son del tipo *semáforos nombrados*, inspirados en los semáforos definidos por POSIX. A continuación, se listan sus características principales:

- Son administrados por el kernel.
- Están disponibles globalmente para todos los procesos del sistema operativo (no hay semáforos privados).
- Su estado se preserva mientras el SO esté activo (se pierden entre reinicios).
- Cada semáforo tiene un "nombre" que lo identifica con el kernel, en nuestro caso los nombres son números enteros entre 0 y un límite máximo (idea similar a los file descriptors).

### 1. Syscalls:

- **sem_open(int sem, int value)**: Abre y/o inicializa el semáforo `sem` con un valor arbitrario `value`.
- **sem_close(int sem)**: Libera el semáforo `sem`.
- **sem_up(int sem)**: Incrementa el semáforo `sem`, desbloqueando los procesos cuando su valor es 0.
- **sem_down(int sem)**: Decrementa el semáforo `sem`, bloqueando los procesos cuando su valor es 0 (el valor del semáforo nunca puede ser menor a 0).

### 2. Programa `pingpong`

El programa sincroniza la escritura en pantalla de la cadena "ping" y "pong" utilizando semáforos. Este comando toma un argumento `N` (rally), que indicará cuántas veces aparecerán "ping" y "pong" intercalados.

- Un proceso imprime "ping" N veces, pero nunca dos "ping" seguidos sin que haya un "pong" intermedio.
- El otro proceso imprime "pong" N veces, sin repetir "pong" dos veces consecutivas sin un "ping" en medio.
- La secuencia siempre comienza con "ping".

Ejemplo:  
```bash
$ pingpong 1
ping
pong

En caso de error, se deberá mostrar un mensaje comenzando con `ERROR`.

```bash
$ pingpong -1
ERROR: El número de rounds debe ser mayor a 0.
```

## Instalación de XV6 y puesta en marcha
1. Instalar QEMU:
  
  ```bash
  sudo apt-get install qemu-system-riscv64 gcc-riscv64-linux-gnu
  ```
  
2. Compilar e iniciar XV6:  
  (Dentro del directorio `xv6-riscv`)
  ```bash
  make qemu
  ```
  
3. Opcional: Usar Docker para evitar instalación local de dependencias:
  
  ```bash
  docker build --tag 'xv6-env-so' - < Dockerfile.xv6
  docker run -it --rm -v $(pwd):/home/xv6/xv6-riscv xv6-env-so
  ```