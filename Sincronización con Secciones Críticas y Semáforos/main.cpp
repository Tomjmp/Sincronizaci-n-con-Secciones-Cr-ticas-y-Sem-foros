/*
 * main.cpp — Sincronización con semáforos POSIX
 *
 * Demuestra el uso correcto de sem_t para proteger una sección crítica
 * compartida entre múltiples hilos. El resultado final de `counter`
 * debe ser exactamente 5000 (5 hilos × 1000 iteraciones).
 *
 * Nota: se usa sem_open (semáforo con nombre) en lugar de sem_init porque
 * macOS deprecó sem_init. En Linux ambas funciones son equivalentes.
 */

#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>   // O_CREAT
#include <cstring>   // strerror
#include <cerrno>

// Variable compartida por todos los hilos
int counter = 0;

// Semáforo POSIX con nombre (funciona en Linux y macOS)
sem_t* sem = nullptr;
const char* SEM_NOMBRE = "/sem_contador_actividad";

// Número de hilos e iteraciones por hilo
const int NUM_HILOS   = 5;
const int ITERACIONES = 1000;

// Función que ejecuta cada hilo
void* incrementar(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < ITERACIONES; ++i) {
        // --- Entrada a la sección crítica ---
        // sem_wait decrementa el semáforo; si vale 0 bloquea hasta que
        // otro hilo llame sem_post (garantía de exclusión mutua).
        sem_wait(sem);

        std::cout << "Hilo " << id << " entrando a sección crítica "
                  << "(counter actual: " << counter << ")\n";

        // Sección crítica: acceso exclusivo a la variable compartida
        ++counter;

        std::cout << "Hilo " << id << " saliendo de sección crítica  "
                  << "(counter ahora:  " << counter << ")\n";

        // --- Salida de la sección crítica ---
        // sem_post incrementa el semáforo, liberando a otro hilo en espera.
        sem_post(sem);
    }

    return nullptr;
}

int main() {
    // Limpiar semáforo previo si quedó de una ejecución anterior
    sem_unlink(SEM_NOMBRE);

    // Crear semáforo con nombre:
    //   O_CREAT  → crearlo si no existe
    //   0644     → permisos de archivo
    //   1        → valor inicial = 1 → mutex binario (solo un hilo entra)
    sem = sem_open(SEM_NOMBRE, O_CREAT, 0644, 1);
    if (sem == SEM_FAILED) {
        std::cerr << "Error al crear semáforo: " << strerror(errno) << "\n";
        return 1;
    }

    std::cout << "=== Programa CON sincronización (semáforo POSIX) ===\n";
    std::cout << "Ejecutando " << NUM_HILOS << " hilos con "
              << ITERACIONES << " iteraciones cada uno...\n\n";

    pthread_t hilos[NUM_HILOS];
    int ids[NUM_HILOS];

    // Crear los 5 hilos
    for (int i = 0; i < NUM_HILOS; ++i) {
        ids[i] = i + 1;
        pthread_create(&hilos[i], nullptr, incrementar, &ids[i]);
    }

    // Esperar a que todos los hilos terminen antes de leer counter
    for (int i = 0; i < NUM_HILOS; ++i) {
        pthread_join(hilos[i], nullptr);
    }

    std::cout << "\n=== Resultado final ===\n";
    std::cout << "Valor de counter: " << counter << "\n";
    std::cout << "Valor esperado:   5000\n";
    std::cout << (counter == 5000 ? "Correcto — el semáforo garantizo exclusion mutua.\n"
                                  : "Incorrecto — hubo condicion de carrera.\n");

    // Cerrar y eliminar el semáforo del sistema
    sem_close(sem);
    sem_unlink(SEM_NOMBRE);

    return 0;
}
