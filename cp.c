/*
Implementare una versione semplificata del comando cp

$ cp filename_1 filename_2
dove:

filename_1 filename_2 rappresentano sorgente e destinazione della copia;
il comando copia il contenuto di filename_1 all'interno di filename_2.
*/

#include <stdio.h>
#include <stdlib.h>
#define BUFFER_LENGTH 1024


int cp_function(FILE* filename_1, FILE* filename_2);


int main(int argc, char* argv[]) {
    if (argc != 3) {
        if (argc == 1) {
            fprintf(stderr, "%s: missing file operand\n", argv[0]);
            return EXIT_FAILURE;
        }
        else if (argc == 2) {
            fprintf(stderr, "%s: missing file operand after '%s'\n", argv[0], argv[1]);
            return EXIT_FAILURE;
        }
        else if (argc > 3) {
            fprintf(stderr, "%s: No such file or directory to the target\n", argv[0]);
            return EXIT_FAILURE;
        }
    }
    
    FILE* filename_1;
    FILE* filename_2;

    if (!(filename_1 = fopen(argv[1], "rb"))) {
        fprintf(stderr, "%s: cannot open '%s' for reading: Permission denied\n", argv[0], argv[1]);
        return EXIT_FAILURE;
    }
    else {
        if (!(filename_2 = fopen(argv[2], "wb"))) {
            fprintf(stderr, "%s: cannot open '%s' for writing: Permission denied\n", argv[0], argv[2]);
            fclose(filename_1);
            return EXIT_FAILURE;
        }
        else {
            int check = cp_function(filename_1, filename_2);
            fclose(filename_1);
            fclose(filename_2);
            if (check == EXIT_FAILURE) {
                fprintf(stderr, "%s: error in the cp operation from %s to %s\n", argv[0], argv[1], argv[2]);
                return EXIT_FAILURE;
            }
        }
    }

    return EXIT_SUCCESS;
}

int cp_function(FILE* filename_1, FILE* filename_2) {
    if (filename_1 == NULL || filename_2 == NULL) {
        fprintf(stderr, "Error in one or plus of the function's arguments\n");
        return EXIT_FAILURE;
    }
    size_t          num_read;
    unsigned char   buffer[BUFFER_LENGTH];

    while ((num_read = fread(buffer, sizeof(*buffer), BUFFER_LENGTH, filename_1)) > 0) {
        if (fwrite(buffer, sizeof(*buffer), num_read, filename_2) != num_read) {
            printf("Error in the copy operation, retry!\n");
            return EXIT_FAILURE;
        };
    }
    return EXIT_SUCCESS;
}