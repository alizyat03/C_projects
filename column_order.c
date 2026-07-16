/*
Data una matrice dinamica:
Scrivere:
void sort_columns(struct matrix* m);
che ordina le colonne in base alla somma degli elementi della colonna.
*/

#include <stdio.h>
#include <stdlib.h>

struct matrix {
    size_t rows;
    size_t cols;
    int** data;
};

void matrix_fill(struct matrix* matrice);

int column_sum(const struct matrix *m, size_t col);

void swap_columns(struct matrix *m, size_t c1, size_t c2);

void sort_columns(struct matrix *m);

int main() {
    struct matrix matrice = {0, 0, NULL};

    matrice.rows = 0;
    matrice.cols = 0;

    int ch;

    do {
        printf("\tSeleziona la dimensione di righe della matrice: ");
        if (((scanf("%zu", &matrice.rows)) != 1) || (matrice.rows == 0)) {
            printf("Selezione errata della dimensione, riprova!\t");
            while ((ch = getchar()) != EOF && ch != '\n');
            matrice.rows = 0;
            continue;
        }
    } while (matrice.rows == 0);


    do {
        printf("\tSeleziona la dimensione di colonne della matrice: ");
        if (((scanf("%zu", &matrice.cols)) != 1) || (matrice.cols == 0)) {
            printf("Selezione errata della dimensione, riprova!\t");
            while ((ch = getchar()) != EOF && ch != '\n');
            matrice.cols = 0;
            continue;
        }
    } while (matrice.cols == 0);

    matrice.data = malloc(sizeof(*matrice.data) * matrice.rows);
    if (matrice.data == NULL) {
        printf("Errore nell'allocazione della memoria dinamica!\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < matrice.rows; i++) {
        matrice.data[i] = malloc(sizeof(*matrice.data[i]) * matrice.cols);
        if (matrice.data[i] == NULL) {
            for (size_t k = 0; k < i; k++) {
                free(matrice.data[k]);
            }
            free(matrice.data);
            return EXIT_FAILURE;
        }
    }

    matrix_fill(&matrice);

    for (size_t i = 0; i < matrice.rows; i++) {
        for (size_t j = 0; j < matrice.cols; j++) {
            if (j == 0) {
                printf("[%d ", matrice.data[i][j]);
            }
            else if (j == (matrice.cols - 1)) {
                printf("%d]\n", matrice.data[i][j]);
            }
            else {
                printf(", %d ", matrice.data[i][j]);
            }
        }
    }

    int array_sum[matrice.cols];

    for (size_t j = 0; j < matrice.cols; j++) {
            array_sum[j] = column_sum(&matrice, j);
        }

    for (size_t j = 0; j < matrice.cols; j++) {
        printf("Somma colonna %zu della matrice = %d\n", j, array_sum[j]);
    }

    sort_columns(&matrice);

    for (size_t i = 0; i < matrice.rows; i++) {
        for (size_t j = 0; j < matrice.cols; j++) {
            if (j == 0) {
                printf("[%d ", matrice.data[i][j]);
            }
            else if (j == (matrice.cols - 1)) {
                printf("%d]\n", matrice.data[i][j]);
            }
            else {
                printf(", %d ", matrice.data[i][j]);
            }
        }
    }

    int new_array_sum[matrice.cols];

    for (size_t j = 0; j < matrice.cols; j++) {
            new_array_sum[j] = column_sum(&matrice, j);
        }

    for (size_t j = 0; j < matrice.cols; j++) {
        printf("Somma colonna %zu della matrice = %d\n", j, new_array_sum[j]);
    }

    for (size_t i = 0; i < matrice.rows; i++) {
        free(matrice.data[i]);
    }
    free(matrice.data);

    return 0;
}

void matrix_fill(struct matrix* matrice) {
    if (matrice == NULL) {
        return;
    }
    
    size_t i = 0;
    size_t j = 0;

    int ch;

    while (i < matrice->rows) {
        while (j < matrice->cols) {
            printf("Seleziona l'elemento che occupa la posizione di indice [%zu][%zu] della matrice: ", i, j);
            if ((scanf("%d", &matrice->data[i][j])) != 1) {
                printf("Selezione errata dell'elemento, riprova!\n");
                while ((ch = getchar()) != EOF && ch != '\n');
                continue;
            }
            j++;
        }
        j = 0;
        i++;
    }
    return;
}

int column_sum(const struct matrix *m, size_t col) {
    if (m == NULL) {
        printf("Errore nell'argomento relativo alla matrice passata alla funzione!\n");
        return EXIT_FAILURE;
    }
    int sommer = 0;
    for (size_t i = 0; i < m->rows; i++) {
        sommer+= m->data[i][col];
    }
    return sommer;
}

void sort_columns(struct matrix *m) {
    if (m == NULL) {
        printf("Errore nell'argomento relativo alla matrice passata alla funzione!\n");
        return;
    }

    for (size_t i = 0; i < m->cols; i++) {
        for (size_t j = 0; j < ((m->cols) - i - 1); j++) {
            if (column_sum(m, j + 1) < column_sum(m, j)) {
                swap_columns(m, j, j + 1);
            }
        }
    }

    return;
}

void swap_columns(struct matrix *m, size_t c1, size_t c2) {
    if (m == NULL) {
        printf("Errore nell'argomento relativo al puntatore a struttura di matrice passato alla funzione!\n");
        return;
    }
    for (size_t i = 0; i < m->rows; i++) {
        int temp = m->data[i][c1];
        m->data[i][c1] = m->data[i][c2];
        m->data[i][c2] = temp;
    }
}


