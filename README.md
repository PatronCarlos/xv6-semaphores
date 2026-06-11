# XV6 Named Semaphores

🇪🇸 Spanish version: [README_ES.md](README_ES.md)

## Overview

This project implements POSIX-inspired named semaphores in the XV6 RISC-V operating system kernel. The implementation provides synchronization primitives managed by the kernel and exposed to user-space programs through custom system calls.

Developed as part of the Operating Systems course at FaMAF (Faculty of Mathematics, Astronomy, Physics and Computing), National University of Córdoba (UNC).

## Features

* Kernel-managed named semaphores
* User-space access through custom system calls
* Process synchronization primitives
* POSIX-inspired semaphore interface
* Global semaphore visibility across processes
* Synchronization example using a Ping-Pong application

## Implemented System Calls

* `sem_open(int sem, int value)`
* `sem_close(int sem)`
* `sem_up(int sem)`
* `sem_down(int sem)`

These system calls allow user programs to create, manage and synchronize processes using kernel-level semaphores.

## Technologies

* C
* XV6 RISC-V
* Operating Systems
* Process Synchronization
* Kernel Development

## Academic Context

Developed for the Operating Systems course at FaMAF, National University of Córdoba (UNC).
