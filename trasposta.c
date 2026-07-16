/*
Scrivere:
struct matrix* transpose_matrix(const struct matrix* m);
che crea una nuova matrice dinamica trasposta.
Vincoli:
•	nessun array statico; 
•	gestione completa degli errori; 
•	memoria liberata correttamente. 

*/

#include <stdio.h>
#include <stdlib.h>

struct matrix {
    size_t rows;
    size_t cols;
    int** data;
};

struct matrix* transpose_matrix(const struct matrix* m);

void matrix_fill(struct matrix* m);


int main () {
    struct matrix matrice = {0, 0, NULL};

    int ch;
    do {
        printf("Seleziona la dimensione di righe della matrice: ");
        if (((scanf("%zu", &matrice.rows)) != 1) || (matrice.rows == 0)) {
            printf("Errore nell'operazione di input della dimensione, riprova!\n");
            while ((ch = getchar()) != EOF && ch != '\n');
            matrice.rows = 0;
            continue;
        }
    } while (matrice.rows == 0);

    do {
        printf("Seleziona la dimensione di colonne della matrice: ");
        if (((scanf("%zu", &matrice.cols)) != 1) || (matrice.cols == 0)) {
            printf("Errore nell'operazione di input della dimensione, riprova!\n");
            while ((ch = getchar()) != EOF && ch != '\n');
            matrice.cols = 0;
            continue;
        }
    } while (matrice.cols == 0);

    printf("\tRighe della matrice == %zu\n\tColonne della matrice == %zu\n", matrice.rows, matrice.cols);

    matrice.data = malloc(sizeof(*matrice.data) * matrice.rows);

    if (matrice.data == NULL) {
        printf("Errore di allocazione della memoria dinamica per la matrice multidimensionale!\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < matrice.rows; i++) {
        matrice.data[i] = malloc((sizeof(*matrice.data[i]) * matrice.cols));
        if (matrice.data[i] == NULL) {
            printf("Errore nell'allocazione di memoria dinamica!\n");
            for (size_t k = 0; k < i; k++) {
                free(matrice.data[k]);
            }
            free(matrice.data);
            return EXIT_FAILURE;
        }
    }

    matrix_fill(&matrice);

    printf("\t----------\tMatrice A\t----------\t\n");

     for (size_t i = 0; i < matrice.rows; i++) {
        for (size_t j = 0; j < matrice.cols; j++) {
            if (j == 0) {
                printf("[%d ", matrice.data[i][j]);
            }
            else if (j == ((matrice.cols) - 1)) {
                printf("%d]\n", matrice.data[i][j]);
            }
            else {
                printf(", %d ,", matrice.data[i][j]);
            }
        }
    }

    struct matrix* matrice_trasposta = transpose_matrix(&matrice);

    if (matrice_trasposta == NULL) {
        printf("Errore nel puntatore a struttura della matrice!\n");
        return EXIT_FAILURE;
    }

    printf("\t------\tMatrice trasposta di A\t------\t\n");

    for (size_t i = 0; i < matrice_trasposta->rows; i++) {
        for (size_t j = 0; j < matrice_trasposta->cols; j++) {
            if (j == 0) {
                printf("[%d ", matrice_trasposta->data[i][j]);
            }
            else if (j == ((matrice_trasposta->cols) - 1)) {
                printf("%d]\n", matrice_trasposta->data[i][j]);
            }
            else {
                printf(", %d , ", matrice_trasposta->data[i][j]);
            }
        }
    }

    for (size_t i = 0; i < matrice_trasposta->rows; i++) {
        free(matrice_trasposta->data[i]);
    }
    free(matrice_trasposta->data);

    for (size_t i = 0; i < matrice.rows; i++) {
        free(matrice.data[i]);
    }
    free(matrice.data);
    return 0;
}

void matrix_fill(struct matrix* m) {
    if (m == NULL) {
        printf("Errore nel passaggio del puntatore alla matrice alla funzione, riprova!\n");
        return;
    }
    size_t i = 0;
    size_t j = 0;

    int ch;

    while (i < m->rows) {
        while (j < m->cols) {
            printf("Seleziona l'elemento che occupa la posizione di indice [%zu][%zu] della matrice: ", i, j);
            if ((scanf("%d", &m->data[i][j])) != 1) {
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

struct matrix* transpose_matrix(const struct matrix* m) {
    struct matrix* matrice_trasposta = NULL;
    if (m == NULL) {
        printf("Errore nel passaggio alla funzione del puntatore a struttura!\n");
        return NULL;
    }
    matrice_trasposta = (struct matrix*) malloc(sizeof(struct matrix));

    if (matrice_trasposta == NULL) {
        return matrice_trasposta;
    }

    matrice_trasposta->rows = m->cols;
    matrice_trasposta->cols = m->rows;

    matrice_trasposta->data = malloc(sizeof(*matrice_trasposta->data) * matrice_trasposta->rows);

    if (matrice_trasposta->data == NULL) {
        printf("Errore di allocazione della memoria dinamica, riprova!\n");
        return NULL;
    }

    for (size_t i = 0; i < matrice_trasposta->rows; i++) {
        matrice_trasposta->data[i] = malloc(sizeof(*matrice_trasposta->data[i]) * matrice_trasposta->cols);
        if (matrice_trasposta->data[i] == NULL) {
            for (size_t k = 0; k < i; k++) {
                free(matrice_trasposta->data[k]);
            }
            free(matrice_trasposta->data);
            return NULL;
        }
    }

    for (size_t i = 0; i < matrice_trasposta->rows; i++) {
        for (size_t j = 0; j < matrice_trasposta->cols; j++) {
            matrice_trasposta->data[i][j] = m->data[j][i];
        }
    }
    return matrice_trasposta;
}

