/*

*/


#include <stdio.h>
#include <stdlib.h>

struct element {
    size_t row;
    size_t col;
    int value;
};

struct element *compress_matrix(const int *matrix, size_t rows, size_t cols, size_t *n_elements);

void sort_elements(struct element *v, size_t n);

int main() {
    size_t n_rows = 0;
    size_t n_cols = 0;

    int ch;

    do {
        printf("Seleziona la dimensione del numero di righe della matrice: ");
        if ((scanf("%zu", &n_rows)) != 1) {
            printf("Errore nella dimensione definita, riprova! ");
            while ((ch = getchar()) != EOF && ch != '\n');
            n_rows = 0;
            continue;
        }
    } while (n_rows == 0);

    do {
        printf("Seleziona la dimensione del numero di colonne della matrice: ");
        if ((scanf("%zu", &n_cols)) != 1) {
            printf("Errore nella dimensione definita, riprova! ");
            while ((ch = getchar()) != EOF && ch != '\n');
            n_cols = 0;
            continue;
        }
    } while (n_cols == 0);

    int** matrice = malloc(sizeof(int*) * n_rows);
    if (matrice == NULL) {
        printf("Errore nell'allocazione della memoria dinamica!\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < n_cols; i++) {
        matrice[i] = malloc(sizeof(int) * n_cols);
        if (matrice[i] == NULL) {
            for (size_t k = 0; k < i; k++) {
                free(matrice[k]);
            }
            return EXIT_FAILURE;
        }
    }

    for (size_t i = 0; i < n_rows; i++) {
        for (size_t j = 0; j < n_cols; j++) {
            printf("Inserisci elemento [%zu][%zu] della matrice: ", i, j);
            if ((scanf("%d", &matrice[i][j])) != 1) {
                printf("Errore nell'inserimento del valore in matrice. ");
                while ((ch = getchar()) != EOF && ch != '\n');
                j--;
                continue;
            }
        }
    }

    size_t n_elements = 0;

    for (size_t i = 0; i < n_rows; i++) {
        for (size_t j = 0; j < n_cols; j++) {
            if ((matrice[i][j]) != 0) {
                n_elements++;
            }
        }
    }

    printf("Numero elementi della matrice diversi da 0 = %zu\n", n_elements);
    

    return EXIT_SUCCESS;
}

struct element *compress_matrix(const int *matrix, size_t rows, size_t cols, size_t *n_elements) {
    if ((matrix == NULL) || (n_elements == NULL)) {
        printf("Errore in uno o più degli argomenti passati alla funzione");
        return NULL;
    }
    

    size_t i = 0;

    struct element* elementi = malloc(sizeof(elementi) * (long unsigned int)n_elements);

    if (elementi == NULL) {
        fprintf(stderr, "Errore di allocazione della memoria!\n");
        return NULL;
    }

    while (i < *n_elements) {
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < cols; j++) {
                if ((matrix[(i * rows) + j]) != 0) {
                    elementi[i].row = i;
                    elementi[i].col = j;
                    elementi[i].value = matrix[(i * rows) + j];
                }
            }
        }
    }

    return EXIT_SUCCESS;

}

/* void sort_elements(struct element *v, size_t n) {
    if (v == NULL) {
        printf("Errore nel passaggio dell'argomento alla funzione!\n");
        return;
    }

    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < (n - 1 - i); j++) {
            if (compress_matrix())
        }
    }
}
    */

