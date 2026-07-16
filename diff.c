/*
Implementare una versione semplificata del comando diff

$ diff filename_1 filename_2
dove:

filename_1, filename_2 rappresentano due nomi di file da confrontare;
Il comando confronta il contenuto dei 2 file riga per riga e mostra all'utente le eventuali differenze. In particolare, in caso 2 righe corrispondenti siano diverse (ad esempio, la terza riga di entrambi i file),
il comando stampa le due versioni. Infine, in caso i due file abbiano un numero diverso di linee, vanno mostrate in output tutte le linee in più del file più lungo. Il comando esce con 0 se i file sono uguali, 
1 se sono diversi, 2 in caso di problemi.
*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int diff_function(FILE* source, FILE* destination);

int main(int argc, char* argv[]) {
    if (argc != 3) {
        if (argc == 1) {
            fprintf(stderr, "%s: missing operand after '%s'\n", argv[0], argv[0]);
            return EXIT_FAILURE;
        }
        else if (argc == 2) {
            fprintf(stderr, "%s: missing operand after '%s'\n", argv[0], argv[1]);
            return EXIT_FAILURE;
        }
        else if (argc > 3) {
            fprintf(stderr, "%s: extra operand '%s'\n", argv[0], argv[3]);
            return EXIT_FAILURE;
        }
    }

    FILE *source = fopen(argv[1], "rb");
    if (!source) {
        fprintf(stderr, "%s: cannot open %s\n", argv[0], argv[1]);
        return EXIT_FAILURE;
    }
    
    FILE *destination = fopen(argv[2], "rb");
    if (!destination) {
        fprintf(stderr, "%s: cannot open %s\n", argv[0], argv[2]);
        fclose(source);
        return EXIT_FAILURE;
    }

    int different = diff_function(source, destination);
    fclose(source);
    fclose(destination);

    if (different == 0) {
        printf("0");
        return EXIT_SUCCESS;
    }
    else if (different == 1) {
        printf("1");
        return EXIT_FAILURE;
    }
    
    else if (different == 2) {
        fprintf(stderr, "%s : Error in the diff operations between the files %s and %s\n", argv[0], argv[1], argv[2]);
        return EXIT_FAILURE;
        }

    return EXIT_SUCCESS;
}

int diff_function(FILE* source, FILE* destination) {
    int different = 0;
    
    if ((source == NULL) || (destination == NULL)) {
        fprintf(stderr, "Error in one or plus of the function's arguments\n");
        different = 2;
        return different;
    }

    char* line_1 = NULL;
    char* line_2 = NULL;
    
    size_t size_1 = 0;
    size_t size_2 = 0;

    size_t counter_1 = 0;
    size_t counter_2 = 0;

    ssize_t nread_1;
    ssize_t nread_2;

    while (((nread_1 = getline(&line_1, &size_1, source)) != -1) && ((nread_2 = getline(&line_2, &size_2, destination)) != -1)) {
        if (strcmp(line_1, line_2) != 0) {
            printf("[%zu]: %s\n[%zu]: %s", counter_1 , line_1, counter_2, line_2);
            different = 1;
        }
        counter_1++;
        counter_2++;
    }

    while ((nread_1 = getline(&line_1, &size_1, source)) != -1) {
        printf("[%zu]: %s", counter_1, line_1);
        counter_1++;
    }

    while ((nread_2 = getline(&line_2, &size_2, destination)) != -1) {
        printf("[%zu]: %s", counter_2, line_2);
        counter_2++;
    }
    free(line_1);
    free(line_2);

    return EXIT_SUCCESS;
}