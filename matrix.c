#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 20
#define THREADS 10

int matA[SIZE][SIZE];
int matB[SIZE][SIZE];
int sum[SIZE][SIZE];
int diff[SIZE][SIZE];
int prod[SIZE][SIZE];

typedef struct {
    int start;
    int end;
} ThreadData;

// -------------------------------------
// Thread: Addition
// -------------------------------------
void *add_thread(void *arg) {
    ThreadData *t = (ThreadData *)arg;
    for (int i = t->start; i < t->end; i++) {
        for (int j = 0; j < SIZE; j++) {
            sum[i][j] = matA[i][j] + matB[i][j];
        }
    }
    pthread_exit(NULL);
}

// -------------------------------------
// Thread: Subtraction
// -------------------------------------
void *sub_thread(void *arg) {
    ThreadData *t = (ThreadData *)arg;
    for (int i = t->start; i < t->end; i++) {
        for (int j = 0; j < SIZE; j++) {
            diff[i][j] = matA[i][j] - matB[i][j];
        }
    }
    pthread_exit(NULL);
}

// -------------------------------------
// Thread: Dot Product
// -------------------------------------
void *dot_thread(void *arg) {
    ThreadData *t = (ThreadData *)arg;
    for (int i = t->start; i < t->end; i++) {
        for (int j = 0; j < SIZE; j++) {
            int total = 0;
            for (int k = 0; k < SIZE; k++) {
                total += matA[i][k] * matB[k][j];
            }
            prod[i][j] = total;
        }
    }
    pthread_exit(NULL);
}

// -------------------------------------
// Spawn threads for a given function
// -------------------------------------
void run_threads(void *(*func)(void *)) {
    pthread_t tid[THREADS];
    ThreadData args[THREADS];

    int rows = SIZE / THREADS;
    int start = 0;

    for (int t = 0; t < THREADS; t++) {
        args[t].start = start;
        args[t].end = start + rows;
        start += rows;

        pthread_create(&tid[t], NULL, func, (void *)&args[t]);
    }

    for (int t = 0; t < THREADS; t++) {
        pthread_join(tid[t], NULL);
    }
}

// -------------------------------------
// Print matrix helper
// -------------------------------------
void print_matrix(int M[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", M[i][j]);
        }
        printf("\n");
    }
}

// -------------------------------------
// MAIN
// -------------------------------------
int main() {
    srand(time(NULL));

    // Fill matrices with RANDOM values (required)
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matA[i][j] = rand() % 10;
            matB[i][j] = rand() % 10;
        }
    }

    // Print initial matrices (required!)
    printf("Matrix A:\n");
    print_matrix(matA);

    printf("Matrix B:\n");
    print_matrix(matB);

    // Run each operation
    run_threads(add_thread);
    run_threads(sub_thread);
    run_threads(dot_thread);

    // Print results in EXACT order expected
    printf("Matrix Sum:\n");
    print_matrix(sum);

    printf("Matrix Difference:\n");
    print_matrix(diff);

    printf("Matrix Product:\n");
    print_matrix(prod);

    return 0;
}
