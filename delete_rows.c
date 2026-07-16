#include <stdio.h>
#include <stdlib.h>

struct matrix {
    size_t rows;
    size_t cols;
    int** data;
};

int remove_rows(struct matrix* m);
void matrix_fill(struct matrix* m);
int matrix_sum(const int* row, size_t cols);



int main() {
    struct matrix matrice = {0, 0, NULL};

    matrice.rows = 0;
    matrice.cols = 0;

    int ch;
    
    do {
        printf("Seleziona la dimensione richiesta delle righe della matrice: ");
        if (((scanf("%zu", &matrice.rows)) != 1) || (matrice.rows == 0)) {
            printf("Dimensione errata selezionata, riprova!\n");
            while ((ch = getchar()) != EOF && ch != '\n');
            matrice.rows = 0;
            continue;
        }
    } while (matrice.rows == 0);

    do {
        printf("Seleziona la dimensione richiesta delle colonne della matrice: ");
        if (((scanf("%zu", &matrice.cols)) != 1) || (matrice.cols == 0)) {
            printf("Dimensione errata selezionata, riprova!\n");
            while ((ch = getchar()) != EOF && ch != '\n');
            matrice.cols = 0;
            continue;
        }
    } while (matrice.cols == 0);

    matrice.data = malloc(sizeof(*matrice.data) * matrice.rows);
    if (matrice.data == NULL) {
        printf("Errore nell'allocazione dinamica della memoria!\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < matrice.rows; i++) {
        matrice.data[i] = malloc(sizeof(*matrice.data[i]) * matrice.cols);
        if (matrice.data[i] == NULL) {
            printf("Errore di allocazione dinamica della memoria!\n");
            for (size_t k = 0; k < i; k++) {
                free(matrice.data[k]);
            }
            free(matrice.data);
            return EXIT_FAILURE;
        }
    }

    matrix_fill(&matrice);

    int check = remove_rows(&matrice);

    if (check == EXIT_FAILURE) {
        printf("L'operazione di rimozione di righe non è avvenuta correttamente!\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

void matrix_fill(struct matrix* m) {
    if (m == NULL) {
        return;
    }

    size_t i = 0;
    size_t j = 0;

    int ch;

    while (i < m->rows) {
        while (j < m->cols) {
            printf("Seleziona l'elemento della matrice che occupa la posizione [%zu][%zu]:", i, j);
            if ((scanf("%d", &m->data[i][j])) != 1) {
                printf("Selezione errata dell'elemento, riprova!\n");
                while ((ch = getchar()) != EOF && ch != '\n');
                continue;
            } 
            j++;
        }
        i++;
        j = 0;
    }
    return;
}

int matrix_sum(const int* row, int cols) {
    if (row == NULL) {
        printf("Il passaggio della variabile alla funzione non è avvenuto correttamente, riprova!\n");
        return EXIT_FAILURE;
    }

    int sommatore = 0;

    for (size_t i = 0; i < cols; i++) {
        sommatore+= row[i];
    }

    return sommatore;
}

int remove_rows(struct matrix* m) {
    if (m == NULL) {
        printf("Il passaggio della variabile alla funzione non è avvenuto correttamente, riprova!\n");
        return EXIT_FAILURE;
    }

    size_t new_rows = 0;

    int somma_corrente;
    for (size_t i = 0; i < (m->rows); i++) {
        if ((somma_corrente = matrix_sum(m->data[i], m->cols)) < 0) {
            free(m->data[i]);
        }
        else {
            m->data[new_rows] = m->data[i];
            new_rows++;
        }
    }
    m->rows = new_rows;

    realloc(NULL, m->data, new_rows);

    return EXIT_SUCCESS;
}