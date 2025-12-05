#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // Para sleep()
#include <pthread.h> // Para Crear Hilos
#include <time.h>    // Para time() y srand()

//Struct
typedef struct{
    int idChef;
    int numPlatillos;
    int platillosPreparados;
}ChefData;
//Fin Struct

//Variables Globales
pthread_mutex_t hornoMutex; //Bloquear Horno
pthread_mutex_t printMutex; //Bloquear barra de impresion
//Fin Variables Globales

//------------- Firmas -----------------
void *horno(void *arg);
void setBarraEstado(int tiempo);
void printBarraProgreso(int porcentaje);
//----------- Fin firmas ---------------

//------------ Metodos -----------------
int main (){
    int numeroChefs;
    int numeroPlatillos;
    
    srand(time(NULL)); // Inicializar semilla para números aleatorios

    printf("Escribe el numero de chefs que van a usar el horno: \n");
    scanf("%d",&numeroChefs);

    pthread_t chefs[numeroChefs];
    int *ids = malloc(numeroChefs * sizeof(int));

    // Inicializando IDs
    for(int i = 0; i < numeroChefs; i++){
        ids[i] = i + 1; // Chefs numerados desde 1
    }
    
    pthread_mutex_init(&hornoMutex, NULL);
    pthread_mutex_init(&printMutex, NULL); // ¡Falta inicializar este!
    
    //Creacion de Hilos
    for(int i = 0; i < numeroChefs; i++){
        pthread_create(&chefs[i], NULL, horno, (void *)&ids[i]);
    }
    //Fin Creacion de Hilos

    //Esperar que todos los hilos terminen
    for (int i = 0; i < numeroChefs; i++){
        pthread_join(chefs[i], NULL);
    }
    // Fin de Espera de Hilos

    pthread_mutex_destroy(&hornoMutex);
    pthread_mutex_destroy(&printMutex); // ¡Falta destruir este!

    free(ids); //liberar memoria de malloc

    return 0;
}

void *horno(void *arg){
    int *nChef = (int *) arg;
    int tiempoHorneando = rand() % 5 + 2; // de 2 - 6 seg

    // ¡Importante: Usar el mutex del horno!
    pthread_mutex_lock(&hornoMutex);
    
    // Usar printMutex solo para imprimir, no para todo el bloque
    pthread_mutex_lock(&printMutex);
    printf("El chef numero %d esta usando el horno. \n", *nChef);
    printf("Su progreso es el siguiente: \n");
    pthread_mutex_unlock(&printMutex); // ¡Liberar después de imprimir!

    //imprimiendo la barra de estado
    setBarraEstado(tiempoHorneando);

    pthread_mutex_lock(&printMutex);
    printf("El chef numero %d termino de usar el horno. \n", *nChef);
    pthread_mutex_unlock(&printMutex);
    
    pthread_mutex_unlock(&hornoMutex); // ¡Liberar el horno para otros chefs!

    return NULL;
}

void setBarraEstado(int tiempo){
    for(int i = 0; i <= 100; i++){
        printBarraProgreso(i);
        usleep((tiempo * 1000000) / 100); // Dividir tiempo en 100 pasos
    }
    printf("\n");
}

void printBarraProgreso(int porcentaje){
    int cantidad = (porcentaje * 50) / 100;
    
    printf("\r[");
    
    for (int i = 0; i < 50; i++){
        if (i < cantidad){
            printf("#");
        } else {
            printf(" ");
        }
    }
    
    printf("] %3d %%", porcentaje);
    fflush(stdout);
}
//---------- Fin Metodos ---------------