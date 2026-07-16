#include <stdio.h>
#include <stdlib.h>

struct matrix {
    size_t rows;
    size_t cols;
    int** data;
};


int get_row_max(const int *row, size_t cols);
void filter_matrix(struct matrix *m, int T);
int matrix_fill(struct matrix* matrice);

int main() {
    struct matrix matrice = {0, 0, NULL};
    int elemento_soglia;

    int ch;

    do {
        printf("Seleziona la dimensione di righe della matrice: ");
        if ((scanf("%zu", &matrice.rows)) != 1 || (matrice.rows == 0)) {
            printf("Errore nella selezione della dimensione matrice, riprova!\n");
            while ((ch = getchar()) != EOF && ch != '\n');
            matrice.rows = 0;
            continue;
        } 
    } while (matrice.rows == 0);

    do {
        printf("Seleziona la dimensione di colonne della matrice: ");
        if ((scanf("%zu", &matrice.cols)) != 1 || (matrice.cols == 0)) {
            printf("Errore nella selezione della dimensione della matrice, riprova!\n");
            while ((ch = getchar()) != EOF && ch != '\n');
            matrice.cols = 0;
            continue;
        } 
    } while (matrice.cols == 0);

    int controllo_soglia = 0;

    do {
        printf("Seleziona l'elemento soglia da ricercare nella matrice: ");
        if ((scanf("%d", &elemento_soglia)) != 1) {
            controllo_soglia = 1;
            printf("Errore nella seleziona dell'elemento soglia da ricercare, riprova!\n");
            while ((ch = getchar()) != EOF && ch != '\n');
            continue;
        }
        controllo_soglia = 0;
    } while (controllo_soglia == 1);


    printf("\tRighe della matrice == %zu\n\tColonne della matrice == %zu\n\tElemento soglia == %d\n", matrice.rows, matrice.cols, elemento_soglia);

    matrice.data = malloc(sizeof(int*) * matrice.rows);
    if (matrice.data == NULL) {
        printf("Errore nell'allocazione della memoria dinamica! \n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < matrice.rows; i++) {
        matrice.data[i] = malloc(sizeof(int) * matrice.cols);
        if (matrice.data[i] == NULL) {
            for (size_t k = 0; k < i; k++) {
                free(matrice.data[k]);
            }
            free(matrice.data);
            printf("Errore di allocazione in memoria dinamica della matrice!\n");
            return EXIT_FAILURE;
        }
    }

    printf("\t----\tInserimento degli elementi della matrice ! \t----\t\n");

    int check = matrix_fill(&matrice); 
    if (check == EXIT_FAILURE) {
        printf("Errore di passaggio dell'argomento alla funzione!\n");
        for(size_t i = 0; i < matrice.rows; i++) {
            free(matrice.data[i]);
        }
        free(matrice.data);
        return EXIT_FAILURE;
    };

    int array_max[matrice.rows];
    for (size_t i = 0; i < matrice.rows; i++) {
        array_max[i] = get_row_max(matrice.data[i], matrice.cols);
    }

    printf("\n\t----\tMassimi elementi delle righe della matrice!\t----\t\n");

    for (size_t i = 0; i < matrice.rows; i++) {
        printf("\tMassimo elemento riga di indice %zu della matrice = %d\n\n", i, array_max[i]);
    }

    filter_matrix(&matrice, elemento_soglia);


    printf("\t----\tMatrice generata dopo il filtro\t----\t\n");


    for (size_t i = 0; i < matrice.rows; i++) {
        for (size_t j = 0; j < matrice.cols; j++) {
            if (j == 0) {
                printf("\t\t[%d ", matrice.data[i][j]);
            }
            else if (j == (matrice.cols - 1)) {
                printf(", %d]\n", matrice.data[i][j]);
            }
            else {
                printf(", %d", matrice.data[i][j]);
            }
        }
    }

    for (size_t i = 0; i < matrice.rows; i++) {
        free(matrice.data[i]);
    }
    free(matrice.data);


    return EXIT_SUCCESS;
}


int matrix_fill(struct matrix* matrice) {
    if (matrice == NULL) {
        return EXIT_FAILURE;
    }

    int ch;

    size_t i = 0;
    size_t j = 0;

    while (i < matrice->rows) {
        while (j < matrice->cols) {
            printf("Seleziona l'elemento che occupa la posizione [%zu][%zu] nella matrice: ", i, j);
            if ((scanf("%d", &matrice->data[i][j])) != 1) {
                printf("Errore di inserimento dell'elemento in matrice, riprova!\n");
                while ((ch = getchar()) != EOF && ch != '\n');
                continue;
            }
            j++;
        }
        i++;
        j = 0;
    }
    return EXIT_SUCCESS;;
}

int get_row_max(const int *row, size_t cols) {
    if (row == NULL) {
        return EXIT_FAILURE;
    }
    int max = row[0];
    for (size_t i = 0; i < cols; i++) {
        if (max < row[i]) {
            max = row[i];
        }
    }
    return max;
}

void filter_matrix(struct matrix *m, int T) {
    size_t new_rows = 0;

    int massimo_riga;

    for (size_t i = 0; i < (m->rows); i++) {
        if ((massimo_riga = get_row_max(m->data[i], m->cols)) < T) {
            free(m->data[i]);
        }
        else {
            m->data[new_rows] = m->data[i];
            new_rows++;
        }
    }
    m->rows = new_rows;

    int** temp = realloc(m->data, new_rows * sizeof(int*));

    if (temp == NULL) {
        printf("Errore di reallocazione della memoria della matrice!\n");
        return;
    }

    m->data = temp;

    return;
}
