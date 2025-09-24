/**************************************************************************************
 * Fecha: 23/09/25
 * Autor: Santiago Bautista Velasquez
 * Materia: Sistemas Operativos
 * Tema: Concurrencia
 * Objetivo: Hacer una metodología para la implementación de la multiplicación de matrices.
 * La idea principal, es construir paso a paso la implementación para hacer uso de la
 * biblioteca PTHREAD. Se implementa el Algoritmo Clásico de multiplicación de matrices, para
 * matrices cuadradas, es decir, la dimensión de filas es igual a la de columnas.
 * A continuación se describen los paso
 *  - Reserva de memoria
 *      - Creación de punteros para matrices del tipo doble
 *      - Asignación de memoria
 *      - Ingreso de argumentos de entrada (Dimensión matriz, número de hilos)
 *      - Validación argumentos de entrada
 *      - Inicializar las matrices
 *      - Imprimir las matrices
 *      - Función para inicializar las matrices
 *      - Función para imprimir las matrices
 *      - Algoritmo clásico de multiplicación matrices
 *  - Se verifica el resultado
 *      - Función para multiplicación las matrices
 *      - Declaración vector de hilos
 *      - Creación de hilos según tamaño de vector de hilos
 *      - Crear estructura de datos que encapsule los argumentos de entrada de la función MM
 * Implementación de paralelismo: resolución de la multiplicación de matrices
 *  - Se crea el vector de hilos
 *  - Se tiene pendiente la exclusión de los hilos
 *  - Se pasa a globales las matrices
 *  - Encapsular los datos para enviarlos a la función MxM
 *  - Se desencapsulan los datos dentro de la función MxM (descomprimen)
*************************************************************************************/

// Se incluyen las interfaces necesarias

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Se declaran las variables a usar de tipo double

double *mA, *mB, *mC;

// Se llaman a todas las funciones creadas posteriormente 

void iniMatrix(int dim, double *matrix);
void impMatriz(int N, double *m);
void multMM(int N, const double *A, const double *B, double *C);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Numero argumentos incorrectos\n");
        printf("\t$ ejecutable.exe DIM\n");
        return -1;
    }

    int N = (int) strtol(argv[1], NULL, 10);
    if (N <= 0) {
        printf("\nValores deben ser mayor que cero\n");
        return -1;
    }

    
    srand((unsigned) time(NULL));

    mA = (double *) malloc(N * N * sizeof(double));
    mB = (double *) malloc(N * N * sizeof(double));
    mC = (double *) calloc(N * N, sizeof(double));
    if (!mA || !mB || !mC) {
        fprintf(stderr, "Error reservando memoria\n");
        free(mA); free(mB); free(mC);
        return -1;
    }

    iniMatrix(N, mA);
    iniMatrix(N, mB);

    printf("\nMatriz A:");
    impMatriz(N, mA);
    printf("\nMatriz B:");
    impMatriz(N, mB);

    multMM(N, mA, mB, mC);

    printf("\nMatriz C (A*B):");
    impMatriz(N, mC);

    printf("\n\tFin del programa\n");

//Se libera la memoria reservada anteriormete para la ejecucion del programa 

    free(mA);
    free(mB);
    free(mC);
    return 0;
}

void iniMatrix(int dim, double *matrix) {
    for (int i = 0; i < dim * dim; i++) {
        matrix[i] = (double)(rand() % 10);
    }
}

void impMatriz(int N, double *m) {
    if (N <= 10) {
        printf("\n");
        for (int i = 0; i < N * N; i++) {
            if (i % N == 0) printf("\n");
            printf("%8.2f ", m[i]);
        }
        printf("\n");
    } else {
        printf(" (N=%d, omitida para no saturar la salida)\n", N);
    }
}

void multMM(int N, const double *A, const double *B, double *C) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            double suma = 0.0;
            const double *pA = A + i * N;  /* inicio de la fila i */
            const double *pB = B + j;      /* inicio de la col j  */
            for (int k = 0; k < N; k++, pA++, pB += N) {
                suma += (*pA) * (*pB);
            }
            C[i * N + j] = suma;
        }
    }
}
