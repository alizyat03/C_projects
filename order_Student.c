/*
Ogni studente possiede un numero variabile di voti. La funzione sort_students deve ordinare gli studenti in ordine crescente di media.

In caso di media uguale, ordinare alfabeticamente.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct student {
    char name[64];
    size_t exams;
    int *grades;
};

double average(const struct student *s);

void sort_students(struct student *students, size_t n);


int main() {
    size_t number_student = 0;

    int ch;

    do {
        printf("Seleziona il numero di studenti da ordinare: ");
        if ((scanf("%zu", &number_student)) != 1 || (number_student == 0)) {
            printf("Errore nell'inserimento della dimensione selezionata per il numero di studenti. Riprova!\t");
            while ((ch = getchar()) != EOF && ch != '\n');
            number_student = 0;
            continue;
        }
    } while (number_student == 0);

    struct student *array_std = malloc(number_student * sizeof(struct student));

    if (array_std == NULL) {
        printf("Errore di allocazione della memoria dinamica!\n");
        return EXIT_FAILURE;
    }

    size_t i = 0;

    while ( i < number_student ) {
        printf("Seleziona il nome del %zu° studente: ", i + 1);

        if ((scanf("%63s", array_std[i].name)) != 1) {
            printf("Errore nell'inserimento del nome dello studente, riprova!\n");
            while ((ch = getchar()) != EOF && ch != '\n');
            continue;
        }
        i++;
    }

    for (size_t i = 0; i < number_student; i++) {
        printf("Nome del %zu° studente = %s\n", i + 1, array_std[i].name);
    }

    for (size_t i = 0; i < number_student; i++) {
        printf("Seleziona il numero di voti dello studente %s: ", array_std[i].name);
        if ((scanf("%zu", &array_std[i].exams)) != 1) {
            printf("Errore nell'inserimento dell'elemento, riprova!\n");
            while ((ch = getchar()) != EOF && ch != '\n');
            continue; 
        }
    }
    
    for (size_t i = 0; i < number_student; i++) {
        printf("\tNumero di voti dello studente %s == %zu\n", array_std[i].name, array_std[i].exams);
        array_std[i].grades = malloc(sizeof(int) * array_std[i].exams);
        if (array_std[i].grades == NULL) {
            printf("Errore di allocazione della memoria dinamica, riprova!\n");
            return EXIT_FAILURE;
        }
    }

    for (size_t i = 0; i < number_student; i++) {
        size_t j = 0;
        while (j < array_std[i].exams) {
            printf("Seleziona il %zu° voto dello studente %s\n", i+1, array_std[i].name);
            
        }
    }

    double media_voti[number_student];

    for (size_t i = 0; i < number_student; i++) {
        media_voti[i] = average(&array_std[i]);
    }

    for (size_t i = 0; i < number_student; i++) {
        printf("Media voti = %lf\n", media_voti[i]);
    }


}


double average(const struct student *s) {
    if (s == NULL) {
        return EXIT_FAILURE;
    }

    double sommatore = 0;

    for (size_t i = 0; i < s->exams; i++) {
        sommatore+= s->grades[i];
    }
    return sommatore/s->exams;
}