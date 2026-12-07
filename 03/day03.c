#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIM 1024

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <file_input>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Errore apertura file");
        return EXIT_FAILURE;
    }

    // static la mette in memoria globale invece che sullo stack (evita stack overflow)
    static char grid[MAX_DIM][MAX_DIM + 2];
    size_t rows = 0;
    size_t cols = 0;

    while (rows < MAX_DIM && fgets(grid[rows], sizeof(grid[rows]), fp)) {
        size_t len = strcspn(grid[rows], "\r\n");
        if (len == 0) {
            continue;
        }
        grid[rows][len] = '\0';
        if (cols == 0) {
            cols = len;
        }
        rows++;
    }
    fclose(fp);

    printf("Griglia caricata: %zu x %zu\n", rows, cols);

    uint64_t count = 0;

    for (int i = 0; i < cols; i++) {
	    if 
    }

    // La tua logica qui: accedi alle celle con grid[r][c]

    printf("Quadrati trovati: %" PRIu64 "\n", count);
    return EXIT_SUCCESS;
}
