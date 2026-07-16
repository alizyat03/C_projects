/*
Implementare una versione semplificata del comando tail

$ tail n [filename]
dove:

filename rappresenta un nome di file di cui mostrare le ultime n linee. In caso filename non venga indicato, il comando legge da stdin.
*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int function_tail(FILE* filename_1, long n_lines);


int main(int argc, char* argv[]) {
    if (argc == 1) {
        fprintf(stderr, "%s: Errore nel numero di argomenti passati al comando: '%s'", argv[0], argv[0]);
        return EXIT_FAILURE;
    }

    char* endptr;
    long n_lines = strtol(argv[1], &endptr, 10);
    if (endptr == argv[1]) {
        fprintf(stderr, "Conversione di tipo di variabile non avvenuta correttamente!\n");
        return EXIT_FAILURE;
    }
    else if (*endptr != '\0') {
        fprintf(stderr, "Conversione di tipo di variabile non avvenuta correttamente!\n");
        return EXIT_FAILURE;
    }
    else if (n_lines < 0) {
        fprintf(stderr, "Operazione non supportata per questo numero di righe (valore negativo scelto)\n");
        return EXIT_FAILURE;
    }

    if (argc == 2) {
        int check = function_tail(stdin, n_lines);
        if (check == 1) {
            fprintf(stderr, "'%s' : Errore nell'operazione di tail sul file richiesto: '%s'\n", argv[0], argv[2]);
            return EXIT_FAILURE;
        }
    }
    else {
        FILE* fp;
        for (int i = 2; i < argc; i++) {
        if ((fp = fopen(argv[i], "rb")) == NULL) {
            fprintf(stderr, "%s: cannot open '%s' for reading. Error in the operation\n", argv[0], argv[i]);
            
        }
        else {
            if (argc > 3) {
            printf("==> %s <==\n", argv[i]);
        }
        
        int check = function_tail(fp, n_lines);
        if (check == 1) {
            fprintf(stderr, "'%s: Errore nell'operazione di tail sul file richiesto: '%s'", argv[0], argv[i]);
            return EXIT_FAILURE;
        }
        fclose(fp);
        }
        }
    }
    return EXIT_SUCCESS;
}


int function_tail(FILE* filename_1, long n_lines) {
    if (filename_1 == NULL) {
        printf("Errore in uno o più degli argomenti passati alla funzione");
        return 1;
    }

    char *line = NULL;
    size_t size = 0;
    ssize_t nread;

    char** lines_analize = calloc(n_lines, sizeof(*lines_analize));

    if (lines_analize == NULL) {
        fprintf(stderr, "Errore nell'allocazione di memoria");
        return 1;
    }

    long counter = 0;
    long linee_file = 0;

    while ((nread = getline(&line, &size, filename_1)) != -1) {
        if (counter == n_lines) {
            counter = 0;
        }

        free(lines_analize[counter]);

        lines_analize[counter] = strdup(line);

        if (lines_analize[counter] == NULL) {
            fprintf(stderr, "Errore nell'allocazione della linea in memoria\n");
            for (long i = 0; i < counter; i++) {
                free(lines_analize[i]);
            }
            free(lines_analize);
            free(line);
            return EXIT_FAILURE;
        }
        linee_file++;
        counter++;
    }

    long index_start;
    long index_end;

    if (linee_file < n_lines) {
        index_start = 0;
    }
    else {
        index_start = counter;
    }
    
    if (linee_file < n_lines) {
        index_end = linee_file;
    }
    else {
        index_end = n_lines;
    }

    for (long i = 0; i < index_end; i++) {
        long index = (index_start + i) % n_lines;
        printf("%s", lines_analize[index]);
    }

    for (long i = 0; i < n_lines; i++) {
        free(lines_analize[i]);
    }

    free(lines_analize);
    free(line);
    return 0;
}