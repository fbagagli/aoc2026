#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIM 1024

static char grid[MAX_DIM][MAX_DIM + 2];
static size_t rows = 0;
static size_t cols = 0;

int is_inside(int i, int j) {
    if (i >= 0 && i < rows && j >= 0 && j < cols) {
        return 1;
    } else {
        return 0;
    }
}

int find_rotated_cubes(size_t i, size_t j) {
    int count = 0;
    for (size_t a = 1; a + j < cols; a++) {
        for (size_t b = 1; b + i < rows; b++) {
            if (
                is_inside(i+b, j+a) && grid[i+b][j+a] == '#' &&
                is_inside(i+a+b, j+a-b) && grid[i+a+b][j+a-b] == '#' &&
                is_inside(i+a,j-b) && grid[i+a][j-b] == '#'
            )
                count++;
        }
    }
    return count;
}

int find_cubes(size_t s_i, size_t s_j) {
    int count = 0;
    for (size_t j = s_j + 1; j < cols; j++) {
        if (grid[s_i][j] == '#') {
            int side_len = j - s_j;
            // if there is space low, we check if is a square
            size_t row = s_i + side_len;
            if (row < rows) {
                if ( (grid[row][s_j] == '#') &&
                     (grid[row][j] == '#')
                   ) {
                    count++;
                }
            } else {
                break;
            }
        }
    }
    return count;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file_input>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }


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

    printf("Grid loaded: %zu x %zu\n", rows, cols);

    uint64_t count = 0;
    uint64_t rotated_count = 0;

    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            if (grid[i][j] == '#') {
                count += find_cubes(i,j);
            }
        }
    }

    printf("Square found: %" PRIu64 "\n", count);

    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            if (grid[i][j] == '#') {
                rotated_count += find_rotated_cubes(i,j);
            }
        }
    }

    printf("Rotated square found: %" PRIu64 "\n", rotated_count);
    printf("Total square found: %" PRIu64 "\n", count + rotated_count);

    return EXIT_SUCCESS;
}
