/*
Ordinamento delle righe di una matrice
*/


#include <stdio.h>
#include <stdlib.h>

struct matrix {
    size_t rows;
    size_t cols;
    int** data;
};

struct matrix* create_matrix(size_t rows, size_t cols);

int main() {

    size_t rows = 0;
    size_t cols = 0;

    int ch;

    do {
        printf("Seleziona il numero di righe della matrice scelta: \n");
        if((scanf("%lu", &rows) != 1) || (rows == 0)) {
            printf("Errore nella dimensione selezionata, riprova! ");
            rows = 0;
            while (((ch = getchar()) != '\n') && (ch != EOF));
            continue;
        }
    } while (rows == 0);

    do {
        printf("Seleziona il numero di colonne della matrice scelta: \n");
        if((scanf("%lu", &cols) != 1) || (cols == 0)) {
            printf("Errore nella dimensione selezionata, riprova! ");
            cols = 0;
            while (((ch = getchar()) != '\n') && (ch != EOF));
            continue;
        }
    } while (cols == 0);

    printf("Righe matrice == %lu\nColonne matrice == %lu\n", rows, cols);

    struct matrix* matrice = create_matrix(rows, cols);


}


struct matrix* create_matrix(size_t rows, size_t cols) {
    int* matrix = malloc(size * sizeof(rows));
    if (matrix == NULL) {
        fprintf
    }
    
    
    
    return EXIT_SUCCESS;
}

