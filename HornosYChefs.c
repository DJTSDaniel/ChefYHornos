#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

//Struct
typedef struct {
    int idChef;
    int numPlatillos;
    int platillosPreparados;
} ChefData;

//Variables Globales
pthread_mutex_t hornoMutex;
pthread_mutex_t printMutex;

//------------- Firmas -----------------
void *horno(void *arg);
void *chefTrabajando(void *arg);
void setBarraEstado(int tiempo);
void printBarraProgreso(int porcentaje);
void mostrarBarraProgresoTiempoV2(int segundos);
void preparandoIngredientes(int idChef);
//----------- Fin firmas ---------------

//------------ Metodos -----------------
int main() {
    int numeroChefs;
    int numeroPlatillos;
    
    srand(time(NULL));

    printf("Escribe el numero de chefs que van a usar el horno: \n");
    scanf("%d", &numeroChefs);

    printf("Escribe el numero de platillos que prepara cada chef: \n");
    scanf("%d", &numeroPlatillos);

    pthread_t chefs[numeroChefs];
    ChefData datosChefs[numeroChefs];
    
    pthread_mutex_init(&hornoMutex, NULL);
    pthread_mutex_init(&printMutex, NULL);
    
    // Creacion de Hilos
    for(int i = 0; i < numeroChefs; i++) {
        // CORRECCIÓN: Inicializar cada elemento del array correctamente
        datosChefs[i].idChef = i + 1;  // +1 para que empiece en 1
        datosChefs[i].numPlatillos = numeroPlatillos;
        datosChefs[i].platillosPreparados = 0;

        pthread_create(&chefs[i], NULL, chefTrabajando, (void *)&datosChefs[i]);
    }

    // Esperar que todos los hilos terminen
    for (int i = 0; i < numeroChefs; i++) {
        pthread_join(chefs[i], NULL);
    }

    // Mostrar resumen
    printf("\n========== RESUMEN ==========\n");
    for (int i = 0; i < numeroChefs; i++) {
        printf("Chef %d preparó %d/%d platillos\n", 
               datosChefs[i].idChef,
               datosChefs[i].platillosPreparados,
               datosChefs[i].numPlatillos);
    }

    pthread_mutex_destroy(&hornoMutex);
    pthread_mutex_destroy(&printMutex);

    return 0;
}

void *chefTrabajando(void *arg) {
    ChefData *datosChef = (ChefData *)arg;
    
    // CORRECCIÓN: Cada chef debe preparar M platillos (ciclo for)
    for (int platillo = 1; platillo <= datosChef->numPlatillos; platillo++) {
        preparandoIngredientes(datosChef->idChef);
        
        // Datos para pasar al horno
        int *datosHorno = malloc(2 * sizeof(int));
        datosHorno[0] = datosChef->idChef;
        datosHorno[1] = platillo;
        
        pthread_mutex_lock(&hornoMutex);
        horno((void *)datosHorno);
        pthread_mutex_unlock(&hornoMutex);
        
        datosChef->platillosPreparados++;
        free(datosHorno);  // Liberar memoria
        
        // Pequeña pausa entre platillos
        usleep(rand() % 100000);
    }
    
    return NULL;  // CORRECCIÓN: Añadir return
}

void preparandoIngredientes(int idChef) {
    int tiempoPreparacion = rand() % 3 + 1;
    
    pthread_mutex_lock(&printMutex);
    printf("============ PREPARANDO INGREDIENTES ============");
    printf("Chef %d esta preparando sus ingredientes (%d segundos) \n", idChef, tiempoPreparacion);
    mostrarBarraProgresoTiempoV2(tiempoPreparacion);
    pthread_mutex_unlock(&printMutex);
}

void *horno(void *arg) {
    int *datos = (int *)arg;
    int idChef = datos[0];
    int numPlatillo = datos[1];
    int tiempoHorneando = rand() % 5 + 2;
    
    pthread_mutex_lock(&printMutex);
    printf("=====================HORNEANDO=====================\n");
    printf("El Chef %d esta horneando el platillo %d: \n", idChef, numPlatillo);
    pthread_mutex_unlock(&printMutex);
    
    pthread_mutex_lock(&printMutex); 
    setBarraEstado(tiempoHorneando); //<=== Faltaba bloquear esto por eso se saltaba las lineas
    pthread_mutex_unlock(&printMutex);

    pthread_mutex_lock(&printMutex);
    printf("El Chef %d termino de hornear el platillo %d \n\n", idChef, numPlatillo);
    pthread_mutex_unlock(&printMutex);
    
    return NULL;
}

void setBarraEstado(int tiempo) {
    for(int i = 0; i <= 100; i++) {
        printBarraProgreso(i);
        usleep((tiempo * 1000000) / 100);
    }
    printf("\n");
}

void printBarraProgreso(int porcentaje) {
    int cantidad = (porcentaje * 50) / 100;
    
    printf("\r[");
    
    for (int i = 0; i < 50; i++) {
        if (i < cantidad) {
            printf("#");
        } else {
            printf(" ");
        }
    }
    
    printf("] %3d %%", porcentaje);
    fflush(stdout);
}

void mostrarBarraProgresoTiempoV2(int segundos) {
    const int total_pasos = 50;
    const int intervalo_ms = (segundos * 1000) / total_pasos;
    
    for (int i = 0; i <= total_pasos; i++) {
        printBarraProgreso(i * 2);  // *2 porque 50 pasos = 100%
        usleep(intervalo_ms * 1000);
    }
    printf("\nCompletado!\n \n");
}