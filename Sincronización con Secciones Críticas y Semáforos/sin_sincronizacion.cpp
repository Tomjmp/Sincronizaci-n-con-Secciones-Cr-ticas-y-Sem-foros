/*
 * sin_sincronizacion.cpp — Acceso sin protección (condición de carrera)
 *
 * Versión intencionalmente INCORRECTA: varios hilos modifican `counter`
 * al mismo tiempo sin ningún mecanismo de sincronización. El resultado
 * final probablemente NO sea 5000 porque las operaciones ++counter no
 * son atómicas: internamente son tres instrucciones (leer, sumar, escribir)
 * que pueden entrelazarse entre hilos.
 */

#include <iostream>
#include <pthread.h>

// Variable compartida — SIN protección
int counter = 0;

const int NUM_HILOS   = 5;
const int ITERACIONES = 1000;

// Función que ejecuta cada hilo — sin sección crítica
void* incrementar_sin_sync(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < ITERACIONES; ++i) {
        // ¡PELIGRO! No hay exclusión mutua aquí.
        // Dos hilos pueden leer el mismo valor de counter, ambos sumar 1
        // y escribir el mismo resultado, perdiendo uno de los incrementos.
        std::cout << "Hilo " << id << " incrementando counter (valor: "
                  << counter << ")\n";
        ++counter;  // Lectura-modificación-escritura NO atómica
    }

    return nullptr;
}

int main() {
    std::cout << "=== Programa SIN sincronización ===\n";
    std::cout << "Ejecutando " << NUM_HILOS << " hilos con "
              << ITERACIONES << " iteraciones cada uno...\n\n";

    pthread_t hilos[NUM_HILOS];
    int ids[NUM_HILOS];

    for (int i = 0; i < NUM_HILOS; ++i) {
        ids[i] = i + 1;
        pthread_create(&hilos[i], nullptr, incrementar_sin_sync, &ids[i]);
    }

    for (int i = 0; i < NUM_HILOS; ++i) {
        pthread_join(hilos[i], nullptr);
    }

    std::cout << "\n=== Resultado final (sin sincronización) ===\n";
    std::cout << "Valor de counter: " << counter << "\n";
    std::cout << "Valor esperado:   5000\n";
    std::cout << (counter == 5000
        ? "Por casualidad fue 5000, pero la condición de carrera existe.\n"
        : "✗ Resultado incorrecto — condición de carrera demostrada.\n");

    return 0;
}
