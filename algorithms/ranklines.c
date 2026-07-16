/*
Implementare un programma in C che simula una versione semplificata del comando:

$ ranklines [filename]
*/


#include <stdio.h>
#include <stdlib.h>

struct record {
    char *id;
    int v1, v2, v3;
    int sum;
};

struct record* read_records(size_t *count);
struct record parse_line(char *line);
int compute_sum(int v1, int v2, int v3);
void swap_records(struct record *a, struct record *b);
int compare_records(struct record a, struct record b);
void bubble_sort(struct record *arr, size_t n);
void print_records(struct record *arr, size_t n);
void free_records(struct record *arr, size_t n);


int main() {
    size_t count = 0;
    struct record *arr = read_records(&count);  
}


struct record* read_records(size_t *count) {
    if (count == NULL) {
        fprintf(stderr, "Errore nel parametro passato alla funzione!\n");
        return {0;0;0;0};
    }

    char* line_record = NULL;
    char** lines_file = calloc(capacity,sizeof(*lines_file));
    if (lines_file == NULL) {
        fprintf(stderr, "Errore nell'allocazione della memoria digitale per definire l'array!\n");
    }
    
    size_t count = 0;
    size_t size = 0;
    size_t capacity = 10;
    
    ssize_t nread;

    while ((nread = getline(&line, &size, stdin)) != -1) {
        if (count >= capacity) {
            char** temp = realloc(lines_file, 2*capacity*sizeof(*lines_file));
            if (temp != NULL) {
                lines_file = temp;
                capacity = capacity*2;
            }
        }
        count++;
    }
}