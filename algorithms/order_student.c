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
        printf("Seleziona il numero di studenti: ");
        if (((scanf("%zu", &number_student)) != 1) || (number_student == 0)) {
            printf("Selezione errata del numero di studenti, riprova! ");
            number_student = 0;
            while ((ch = getchar()) != EOF && ch != '\n');
        }
    } while (number_student == 0);

    struct student *studenti = malloc(sizeof(struct student) * number_student);
    if (studenti == NULL) {
        fprintf(stderr, "Errore nell'allocazione dinamica di memoria con malloc!\n");
        return EXIT_FAILURE;
    }

    size_t i = 0;

    do {
            printf("Seleziona il nome del %zu° studente : ", i+1);
            if ((scanf("%63s", studenti[i].name)) != 1) {
                printf("Errore nel salvataggio del nome del %zu° studente:", i+1);
                while ((ch = getchar()) != EOF && (ch != '\n'));
                continue;
            }
            i++;
        } while (i < number_student);

    for (size_t i = 0; i < number_student; i++) {
        studenti[i].exams = 0;
        do {
            printf("Seleziona la dimensione del numero di voti dello studente %s : ", studenti[i].name);
            if ((scanf("%zu", &studenti[i].exams)) != 1) {
                printf("Errore nel salvataggio del numero di voti dello studente %s.\t", studenti[i].name);
                while ((ch = getchar()) != EOF && (ch != '\n'));
                studenti[i].exams = 0;
            }
        } while (studenti[i].exams == 0);

        studenti[i].grades = malloc(sizeof(int) * studenti[i].exams);

        size_t j = 0;

        while (j < studenti[i].exams) {
            printf("Seleziona il %zu° voto dello studente %s: ", j + 1, studenti[i].name);
            if ((scanf("%d", &studenti[i].grades[j])) != 1 || (studenti[i].grades[j] < 18) || (studenti[i].grades[j] > 30)) {
                printf("Selezione errata del voto, riprova. ");
                while ((ch = getchar()) != EOF && ch != '\n');
                continue;
            }
            j++;
        }
    }

    double average_grades[number_student];

    for (size_t i = 0; i < number_student; i++) {
        average_grades[i] = average(&studenti[i]);
        printf("Il voto medio dello studente %s è %0.2f\n", studenti[i].name, average_grades[i]);
    }

    sort_students(studenti, number_student);

    for (size_t i = 0; i < number_student; i++) {
        printf("Studente : %s ==> Media : %0.2f\n", studenti[i].name, average(&studenti[i]));
    }

    for (size_t i = 0; i < number_student; i++) {
        free(studenti[i].grades);
    }

    free(studenti);

    return EXIT_SUCCESS;
}


double average(const struct student *s) {
    if (s == NULL) {
        printf("Errore di memoria nella variabile struct\n");
        return -1.0;
    }

    double sum = 0;

    for (size_t i = 0; i < (s->exams); i++) {
        sum+=(s->grades[i]);
    }

    return (sum/(s->exams));
}

void sort_students(struct student *students, size_t n) {
    if ((students == NULL) || (n == 0)) {
        printf("Errore in uno o più degli argomenti passati alla funzione\n");
    }

    struct student temp;
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < (n - 1 - i); j++) {
            double media_successivo = average(&students[j + 1]);
            double media_attuale = average(&students[j]);
            
            if (media_successivo < media_attuale) {
                temp = students[j + 1];
                students[j+ 1] = students[j];
                students[j] = temp;
            }
            else if (media_successivo == media_attuale) {
                char character_attuale = tolower((int)students[j].name[0]);
                char character_successivo = tolower((int)students[j+1].name[0]);

                if ((character_attuale - character_successivo) > 0) {
                    temp = students[j+1];
                    students[j+1] = students[j];
                    students[j] = temp;
                }
            }
        }
    }
}