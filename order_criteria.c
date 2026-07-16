#include <stdio.h>
#include <stdlib.h>

struct matrix {
    size_t rows;
    size_t cols;
    int** data;
};

void matrix_allocation(struct matrix* m);

int row_sum(const int* row, size_t cols);

void sort_rows(struct matrix* m);

int main() {
    struct matrix matrice = {0, 0, NULL};

    matrice.rows = 0;
    matrice.cols = 0;

    int ch;

    do {
        printf("Seleziona la dimensione delle righe della matrice: ");
        if (((scanf("%zu", &matrice.rows)) != 1) || (matrice.rows == 0)) {
            printf("Selezione errata della dimensione della matrice, riprova!\t");
            while ((ch = getchar()) != EOF && ch != '\n');
            matrice.rows = 0;
            continue;
        }
    } while (matrice.rows == 0);

    do {
        printf("Seleziona la dimensione delle colonne della matrice: ");
        if (((scanf("%zu", &matrice.cols)) != 1) || (matrice.cols == 0)) {
            printf("Selezione errata della dimensione della matrice, riprova!\t");
            while ((ch = getchar()) != EOF && ch != '\n');
            matrice.cols = 0;
            continue;
        }
    } while (matrice.cols == 0);

    printf("\tRighe della matrice == %zu\n\tColonne della matrice == %zu\n", matrice.rows, matrice.cols);

    matrice.data = malloc(sizeof(*matrice.data) * matrice.rows);

    if (matrice.data == NULL) {
        printf("Errore nell'allocazione di memoria dinamica\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < matrice.rows; i++) {
        matrice.data[i] = malloc(sizeof(int) * matrice.cols);
        if (matrice.data[i] == NULL) {
            printf("Errore nell'allocazione di memoria dinamica\n");
            for (size_t k = 0; k < i; k++) {
                free(matrice.data[k]);
            }
            free(matrice.data)
            return EXIT_FAILURE;
        }
    }

    matrix_allocation(&matrice);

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

    sort_rows(&matrice);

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

    for (size_t i = 0; i < matrice.rows; i++) {
        free(matrice.data[i]);
    }
    free(matrice.data);

    return EXIT_SUCCESS;

}

void matrix_allocation(struct matrix* m) {
    if (m == NULL) {
        return;
    }

    int ch;
    size_t i = 0;
    size_t j = 0;

    while (i < m->rows) {
        while (j < m->cols) {
            printf("Seleziona l'elemento che occupa la posizione [%zu][%zu] della matrice: ", i, j);
            if ((scanf("%d", &m->data[i][j]) != 1)) {
                printf("Errore nell'allocazione dell'elemento inserito, riprova!\t");
                while ((ch = getchar()) != EOF && ch != '\n');
                continue;
            }
            j++;
        }
        j = 0;
        i++;
    }
}

int row_sum(const int* row, size_t cols) {
    if (row == NULL) {
        printf("Errore nell'argomento della dimensione di riga passato alla funzione!\n");
        return 1;
    }

    size_t sommatore = 0;
    
    for (size_t i = 0; i < cols; i++) {
        sommatore+=row[i];
    }

    printf("Sommatore riga == %zu\n", sommatore);

    return sommatore;
}

void sort_rows(struct matrix* m) {
    if (m == NULL) {
        printf("Errore nell'argomento passato alla funzione!\n");
        return;
    }

    int somma_corrente;
    int somma_successiva;
    
    int* temp;

    for (size_t i = 0; i < (m->rows); i++) {
        for (size_t j = 0; j < m->rows - i - 1; j++) {
        somma_corrente = row_sum(m->data[j], m->cols);
        somma_successiva = row_sum(m->data[j + 1], m->cols);
        
        if (somma_successiva < somma_corrente) {
            temp = m->data[j + 1];
            m->data[j + 1] = m->data[j];
            m->data[j] = temp;
        }
        }
    }
}