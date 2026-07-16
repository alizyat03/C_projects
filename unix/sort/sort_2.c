/*
Implementare una versione semplificata del comando sort

$ sort [filename]

dove:

filename rappresenta un file di testo da ordinare
in assenza del filename legge da stdin
stampa tutte le righe ordinate alfabeticamente
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int sort_function(FILE* filename);
int compare(const void *a, const void *b);


int main(int argc, char* argv[]) {
    if (argc == 1) {
        int check = sort_function(stdin);
        if (check == EXIT_FAILURE) {
            fprintf(stderr, "%s: Operazione di ordinamento del file non riuscita correttamente!\n", argv[0]);
            return EXIT_FAILURE;
        }
    }

    FILE* filename_1;

    for (int i = 1; i < argc; i++) {
        if (!(filename_1 = fopen(argv[i], "r"))) {
            fprintf(stderr, "%s: Errore nell'operazione dell'estrazione del file %s in modalità lettura per ordinamento!\n", argv[0], argv[i]);
            return EXIT_FAILURE;
        }
        else {
            int check = sort_function(filename_1);
            if (check == EXIT_FAILURE) {
            fprintf(stderr, "%s: Operazione di ordinamento del file non riuscita correttamente!\n", argv[0]);
            return EXIT_FAILURE;
            }
            fclose(filename_1);
        }
    }
    return EXIT_SUCCESS;
}

int sort_function(FILE* filename) {
    char* line = NULL;
    size_t size = 0;
    size_t counter_lines = 0;
    size_t capacity = 10;
    ssize_t nread;
    

    char** lines_file = calloc(capacity, sizeof(*lines_file));

    if (lines_file == NULL) {
        fprintf(stderr, "Errore nell'allocazione della memoria dinamica!\n");
        return EXIT_FAILURE;
    }

    while ((nread = getline(&line, &size, filename)) != -1) {
        
        lines_file[counter_lines] = strdup(line);

        counter_lines++;
        if (counter_lines == capacity) {
            size_t inc_capacity = 2 * capacity;
            char **temp = realloc(lines_file, inc_capacity * sizeof(*lines_file));
            if (temp != NULL) {
                lines_file = temp;
                capacity = inc_capacity;
            }
            else {
                for(size_t i = 0; i < (counter_lines - 1); i++) {
                    free(lines_file[i]);
                }
                free(lines_file);
                free(line);
                lines_file = NULL;
                
                return EXIT_FAILURE;
            }
        }  
    }
    qsort(lines_file, counter_lines, sizeof(char*), compare);
    
    for (size_t i = 0; i < counter_lines; i++) {
        printf("%s", lines_file[i]);
        free(lines_file[i]);
    }
    free(lines_file);
    free(line);


    return EXIT_SUCCESS;
}

int compare(const void *a, const void *b)
{
    const char *s1 = *(const char **)a;
    const char *s2 = *(const char **)b;

    return strcmp(s1, s2);
}
