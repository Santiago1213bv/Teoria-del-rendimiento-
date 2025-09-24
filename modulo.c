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
 *  - Inicializar / Imprimir matrices
 *  - Algoritmo clásico de multiplicación matrices
*************************************************************************************/

// Se incluyen las interfaces necesarias
#include <stdio.h>   // printf
#include <stdlib.h>  // rand
#include "modulo.h"  // firmas de las funciones

// Función para inicializar las matrices (llena con enteros aleatorios 0..9)
void iniMatrix(int dim, double *matrix) {
    for (int i = 0; i < dim * dim; i++) {
        matrix[i] = (double)(rand() % 10);
    }
}

// Función para imprimir las matrices (salida acotada si N > 10)
void impMatriz(int N, double *m) {
    if (N <= 10) {
        printf("\n");
        for (int i = 0; i < N * N; i++) {
            if (i % N == 0) printf("\n");  // salto de línea por fila
            printf("%8.2f ", m[i]);        // ancho fijo y 2 decimales
        }
        printf("\n");
    } else {
        printf(" (N=%d, omitida para no saturar la salida)\n", N);
    }
}

// Algoritmo clásico de multiplicación de matrices cuadradas (triple for)
void multMM(int N, const double *A, const double *B, double *C) {
    // C[i,j] = sum_{k=0..N-1} A[i,k] * B[k,j]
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
