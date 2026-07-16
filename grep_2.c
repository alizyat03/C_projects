/*
Implementare una versione semplificata del comando grep (vedi funzione di libreria strstr())

$ grep string [filename]
dove:

filename rappresenta un nome di file di cui mostrare tutte le linee che contengono string. In caso filename non venga indicato, il comando legge da stdin.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int grep_function (FILE* filename_1, char* string, char* name_file, int argc);

int main(int argc, char* argv[]) {
    if (argc == 1) {
        fprintf(stderr, "Usage: %s [OPTION]... PATTERNS [FILE]...\n", argv[0]);
        return EXIT_FAILURE;
    }

    char* string = argv[1];
    char* name_file;
    FILE* fp;

    if (argc == 2) {
        name_file = stdin;
        int check = grep_function(stdin, string, name_file, argc);
        if (check == EXIT_FAILURE) {
            fprintf(stderr, "%s: Error in the grep operations\n", argv[0]);
        }
        return EXIT_FAILURE;
    }
    
    for (int i = 2; i < argc; i++) {
        if (!(fp = fopen(argv[i], "rb"))) {
            fprintf(stderr, "%s: %s: Permission denied\n", argv[0], argv[i]);
        }
        else {
            name_file = argv[i];
            int check = grep_function(fp, string, name_file, argc);
            if (check == EXIT_FAILURE) {
                fprintf(stderr, "%s: Error in the grep operations to the file %s\n", argv[0], argv[i]);
            }
            fclose(fp);
        }
    }
    return EXIT_SUCCESS;
}

int grep_function (FILE* filename_1, char* string, char* name_file, int argc) {
    if ((filename_1 == NULL) || (string == NULL)) {
        fprintf(stderr, "Error in one or plus function's arguments!\n");
        return EXIT_FAILURE;
    }

    char* line = NULL;
    size_t size = 0;
    ssize_t nread;

    while ((nread = getline(&line, &size, filename_1)) != -1) {
        if ((strstr(line, string)) != NULL) {
            if (argc > 3) {
                printf("%s: %s", name_file, line);
            }
            else {
                printf("%s", line);
            }
        }
    }
    free(line);
    return EXIT_SUCCESS;    
}