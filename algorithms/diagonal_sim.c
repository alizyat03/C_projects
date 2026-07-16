/*
Per ogni riga:

calcolare la differenza assoluta tra la somma della riga e la somma della diagonale principale

Ordinare le righe in base a tale differenza.
*/

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

struct matrix {
    size_t rows;
    size_t cols;
    int** data;
};

int diagonal_sum(const struct matrix* m);
void sort_rows_by_diagonal_distance(struct matrix* m);
int sum_rows(const struct matrix* m);


int main() {

    struct matrix matrice = {0, 0, NULL};
    int ch;

    do {
        printf("Seleziona la dimensione delle righe della matrice:\n");
        if ((scanf("%lu", &matrice.rows)) != 1) {
            printf("Selezione errata della dimensione, riprova!\n");
            matrice.rows = 0;
        }
        while ((ch = getchar()) != '\n' && ch != EOF);

    } while (matrice.rows == 0);

    printf("Il numero di righe è : %lu\n", matrice.rows);

     do {
        printf("Seleziona la dimensione delle colonne della matrice:\n");
        if ((scanf("%lu", &matrice.cols)) != 1) {
            printf("Selezione errata della dimensione, riprova!\n");
            matrice.cols = 0;
        }
        while ((ch = getchar()) != '\n' && ch != EOF);

    } while (matrice.cols == 0);

    printf("Il numero di colonne è : %lu\n", matrice.cols);

    matrice.data = (int**)malloc(sizeof(int*) * matrice.rows);

    if (matrice.data == NULL) {
        fprintf(stderr, "Errore di malloc\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < matrice.rows; i++) {
        matrice.data[i] = (int*)malloc(sizeof(int) * matrice.cols);
        if (matrice.data[i] == NULL) {
            fprintf(stderr, "Errore nell'allocazione di memoria per gestire i dati della matrice");
            for (size_t k = 0; k < i; k++) {
                free(matrice.data[k]);
            }
            return EXIT_FAILURE;
        }
    }

    size_t j = 0;

    for (size_t i = 0; i < matrice.rows; i++) {
        while (j < matrice.cols) {
            printf("Seleziona l'elemento che occupa la posizione [%lu][%lu] della matrice: ", i, j);
            if (scanf("%d", &matrice.data[i][j]) != 1) {
                printf("Selezione errata dell'elemento inserito nella matrice, riprova!\n");
                continue;
            }
            j++;
        }
        j = 0;
    }

    j = 0;

    for (size_t i = 0; i < matrice.rows; i++) {
        while (j < matrice.cols) {
            if (j == 0) {
                printf("[%d,", matrice.data[i][j]);
            }
            else if (j != (matrice.cols - 1)) {
                printf("%d,", matrice.data[i][j]);
            }
            else {
                printf("%d]\n", matrice.data[i][j]);
            }
            j++;
        }
        j = 0;
    }

    int sum_diagonal = diagonal_sum(&matrice);

    printf("Somma diagonale == %d\n", sum_diagonal);

    int sum_righe[matrice.rows];
    
    for (size_t i = 0; i < (matrice.rows); i++) {
        sum_righe[i] = sum_rows(const struct matrix* m);
    }
    
    return EXIT_SUCCESS;
}






int diagonal_sum(const struct matrix* m) {
    if (m == NULL) {
        fprintf(stderr, "Errore nell'argomento passato alla funzione!\n");
        return EXIT_FAILURE;
    }

    int sum_diagonal = 0;

    for (size_t i = 0; i < m->rows; i++) {
        for (size_t j = 0; j < m->cols; j++) {
            if (i == j) {
                sum_diagonal+=m->data[i][j];
            }
        }
    }

    return sum_diagonal;
}

int sum_rows(const struct matrix* m) {
    if (m == NULL) {
        fprintf(stderr, "Errore nell'argomento passato alla funzione!\n");
        return EXIT_FAILURE;
    }

    int somma_riga = 0;

    for (size_t i = 0; i < m->(rows); i++) {
        for (size_t j = 0; j < m->(cols); j++) {
            somma_riga = (m->data[i][j]);
        }
    }
}


void sort_rows_by_diagonal_distance(struct matrix* m) {
    if (m == NULL) {
        fprintf(stderr, "Errore nell'argomento passato alla funzione!\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < m->(rows - 1); i++) {
        for (size_t j = 0; j < (m->rows - j - 1); j++) {
            if ()
        }
    }
}