/*
Implementare una versione semplificata del comando grep (vedi funzione di libreria strstr())

$ grep string [filename]
dove:

filename rappresenta un nome di file di cui mostrare tutte le linee che contengono string. In caso filename non venga indicato, il comando legge da stdin.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int grep_function(FILE* filename_1, char* string);

int main(int argc, char* argv[]) {
    if (argc == 1) {
        fprintf(stderr, "Usage: %s [OPTION]... PATTERNS [FILE]...\n", argv[0]);
        return EXIT_FAILURE;
    }

    char* string = argv[1];

    if (argc == 2) {
        int check = grep_function(stdin, string);
        if (check == EXIT_FAILURE) {
            fprintf(stderr, "%s: Errore nell'operazione svolta!\n", argv[0]);
            return EXIT_FAILURE;
        }

    }
    else {
        int i = 2;
        FILE* fp;
        while (i < argc) {
            if (!(fp = (fopen(argv[i], "r")))) {
                fprintf(stderr, "%s: Errore nell'operazione svolta per l'analisi in modalità di lettura del file %s!\n", argv[0], argv[i]);
            }
            else {
                if (argc > 3) {
                    printf("==> %s <==\n", argv[i]);
                }
                int check = grep_function(fp, string);
                if (check == EXIT_FAILURE) {
                    fprintf(stderr, "%s: Errore nell'operazione svolta sul file %s!\n", argv[0], argv[i]);
                    }
                fclose(fp);
                }
            }
            i++;
        }
    return EXIT_SUCCESS;
}


int grep_function(FILE* filename_1, char* string) {
    if ((filename_1 == NULL ) || (string == NULL)) {
        fprintf(stderr, "Errore in uno o più degli argomenti passati alla funzione, riprova!");
        return EXIT_FAILURE;
    }

    char* line = NULL;
    char* found;
    size_t size = 0;
    ssize_t nread;

    while ((nread = getline(&line, &size, filename_1)) != -1) {
        found = strstr(line, string);
        if (found != NULL) {
            printf("%s", line);
        }
    }

    free(line);
    
    return EXIT_SUCCESS;
}