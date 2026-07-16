/* Implement a function that sorts the rows of a matrix according to the sum of the elements in each row. */

#include <stdio.h>
#include <stdlib.h>

struct matrix {
    size_t rows;
    size_t cols;
    int** data;
};

int get_row_sum(const int* row, size_t cols);
void sort_matrix_rows(struct matrix* m);


int main() {
    struct matrix matrice = {0, 0, NULL};

    int ch;
    do {
        printf("Seleziona la dimensione di righe della matrice: \n");
        if (((scanf("%lu", &matrice.rows)) != 1) || (matrice.rows == 0)) {
            printf("Errore nella dimensione passata in merito alle righe della matrice.");
            while ((ch = getchar()) != EOF && ch != '\n');
            matrice.rows = 0;
            continue;
        }
    } while (matrice.rows == 0);

     do {
        printf("Seleziona la dimensione di colonne della matrice: \n");
        if (((scanf("%lu", &matrice.cols)) != 1) || (matrice.cols == 0)) {
            printf("Errore nella dimensione passata in merito alle colonne della matrice.");
            while ((ch = getchar()) != EOF && ch != '\n');
            matrice.cols = 0;
            continue;
        }
    } while (matrice.cols == 0);

    
    printf("Righe matrice = %lu\nColonne matrice = %lu\n", matrice.rows, matrice.cols);


    matrice.data = malloc(sizeof(int*) * matrice.rows);
    if (matrice.data == NULL) {
        printf("Errore nell'allocazione di memoria\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < matrice.rows; i++) {
        matrice.data[i] = malloc(sizeof(int) * matrice.cols);
        if (matrice.data[i] == NULL) {
            for (size_t j = 0; j < i; j++) {
                free(matrice.data[j]);
            }
            free(matrice.data);
            return EXIT_FAILURE;
        }
    }

    size_t i = 0;
    size_t j = 0;
    
    while (i < matrice.rows) {
        while (j < matrice.cols) {
            printf("Inserisci l'elemento che occupa la posizione di indice [%lu][%lu] della matrice: ", i, j);
            if ((scanf("%d", &matrice.data[i][j])) != 1) {
                printf("Elemento non valido nella matrice. Riprova! ");
                while ((ch = getchar()) != EOF && ch != '\n');
                continue;
            }
            j++;
        }
        j = 0;
        i++;
    } 

    sort_matrix_rows(&matrice);

    for (size_t i = 0; i < matrice.rows; i++) {
        for (size_t j = 0; j < matrice.cols; j++) {
            if (j == 0) {
                printf("[%d ,", matrice.data[i][j]);
            }
            else if (j == (matrice.cols - 1)) {
                printf("%d]\n", matrice.data[i][j]);
            }
            else {
                printf("%d ,", matrice.data[i][j]);
            }
        }
    }

       for (size_t i = 0; i < matrice.rows; i++) {
        free(matrice.data[i]);
    }
    free(matrice.data);
    return EXIT_SUCCESS;
}


int get_row_sum(const int* row, size_t cols) {
    if (row == NULL) {
        printf("Errore all'indirizzo di memoria puntato dalla variabile");
    }
    int sommatore = 0;
    for (size_t i = 0; i < cols; i++) {
        sommatore += row[i];
    }
    return sommatore;
}

void sort_matrix_rows(struct matrix* m) {
    for (size_t i = 0; i < (m->rows - 1); i++) {
        for (size_t j = 0; j < (m->rows - i - 1); j++) {
            if (get_row_sum(m->data[j], m->cols) > get_row_sum(m->data[j + 1], m->cols)) {
                int *temp = m->data[j];
                m->data[j] = m->data[j + 1];
                m->data[j + 1] = temp;
            }
        }
    }
}