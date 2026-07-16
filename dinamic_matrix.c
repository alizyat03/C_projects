/*
Implementare un programma in C che gestisce una matrice di interi allocata dinamicamente e ne consente l’inizializzazione e la stampa.
*/

#include <stdlib.h>
#include <stdio.h>

struct matrix {
    size_t rows;
    size_t cols;
    int **data;
};

void matrix_elements(struct matrix* matrice);
void matrix_printing(struct matrix *matrice);


int main() {
    
    struct matrix mat = {0, 0, NULL};
    mat.rows = 0;
    mat.cols = 0;

    int ch;

    do {
        printf("Seleziona la dimensione del numero di righe della matrice: ");
        if (((scanf("%zu", &mat.rows)) != 1) || (mat.rows == 0)) {
            printf("Selezione errata della dimensione, riprova!\n");
            while ((ch = getchar()) != EOF && ch != '\n');
            mat.rows = 0;
            continue;
        }
    } while (mat.rows == 0); 

     do {
        printf("Seleziona la dimensione del numero di colonne della matrice: ");
        if (((scanf("%zu", &mat.cols)) != 1) || (mat.cols == 0)) {
            printf("Selezione errata della dimensione, riprova!\n");
            while ((ch = getchar()) != EOF && ch != '\n');
            mat.cols = 0;
            continue;
        }
    } while (mat.cols == 0);

    printf("Righe matrice == %zu\nColonne matrice == %zu\n", mat.rows, mat.cols);

    mat.data = malloc(sizeof(int*) * mat.rows);

    for (size_t i = 0; i < mat.rows; i++) {
        mat.data[i] = malloc(sizeof(int) * mat.cols);
        if (mat.data[i] == NULL) {
            fprintf(stderr, "Errore di allocazione di memoria\n");
            for (size_t k = 0; k < i; k++) {
                free(mat.data[k]);
            }
            free(mat.data);
            return EXIT_FAILURE;
        }
    }

    matrix_elements(&mat);

    matrix_printing(&mat);

    for (size_t i = 0; i < mat.rows; i++) {
            free(mat.data[i]);
        }
    free(mat.data);    

    return EXIT_SUCCESS;
}

void matrix_elements(struct matrix *matrix) {
    int ch;

    for (size_t i = 0; i < matrix->rows; i++) {
        for (size_t j = 0; j < matrix->cols; j++) {
            printf("Seleziona l'elemento che occupa la posizione di indice [%zu][%zu] della matrice: ", i, j);
            while ((scanf("%d", &matrix->data[i][j])) != 1) {
                printf("Selezione errata dell'elemento, riprova: ");
                while ((ch = getchar()) != EOF && ch != '\n');
            }
        }
    }
    return;
}

void matrix_printing(struct matrix *matrice) {
    for (size_t i = 0; i < matrice->rows; i++) {
        for (size_t j = 0; j < matrice->cols; j++) {
            if (j == 0) {
                printf("[%d", matrice->data[i][j]);
            }
            else if (j == (matrice->cols - 1)) {
                printf(", %d]\n", matrice->data[i][j]);
            }
            else {
                printf(", %d", matrice->data[i][j]);
            }
        }
    }
    return;
}
