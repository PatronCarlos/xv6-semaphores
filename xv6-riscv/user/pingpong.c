#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{

      if (argc != 2) { // verifica si el usuario escribió 2 argumentos
        printf("ERROR: NO HAY SUFICIENTES ARGUMENTOS.\n" ); 
        printf("Modo de uso: pingpong <número>\n");
        exit(1);
      }
    
    

      int N=atoi(argv[1]); //Leerá el segundo argumento (en este caso el que sigue a "pingpong"), y lo pasará a int. si no es número, devuelve 0.
      if (N<=0) {
          printf("ERROR: INGRESE UN VALOR POSITIVO.\n");
          exit(1);
      }
      
      int rc=fork();
      int i=0;


      int id_sem_child=0;

      int id_sem_parent=1;


      if (rc<0) {

    printf("falló el fork\n");

    exit(1);

        }
          // Inicializo de los semáforos
         sem_open(id_sem_child,1);
         sem_open(id_sem_parent,0);

        if (rc == 0) {  // child

               while(i<N){
                sem_down(id_sem_child); 
                printf ("ping\n");

         sem_up(id_sem_parent);

    i++;

               }
               sem_close(id_sem_child);
                exit(0);
        } else {  // parent



               while(i<N){
                sem_down(id_sem_parent); 
                printf ("pong\n");

         sem_up(id_sem_child);

    i++;

               }
                sem_close(id_sem_parent);

    exit(0);

        }
}
