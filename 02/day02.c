#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define N_WAY (6)

const int distance_matrix[N_WAY][N_WAY] = {
	{6,1,2,3,4,5},
	{5,6,1,2,3,4},
	{4,5,6,1,2,3},
	{3,4,5,6,1,2},
	{2,3,4,5,6,1},
	{1,2,3,4,5,6},
};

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

    uint64_t total = 0;
    int c;

    int prev = 0;
    int act = 0;
    while ((c = fgetc(fp)) != EOF) {
        if (c == '\n' || c == '\r') {
            continue;
        }
	switch (c) {
  		case 'r':
			act = 0;
			break;
		case 'o':
			act = 1;
			break;
		case 'y':
			act = 2;
			break;
		case 'g':
			act = 3;
			break;
		case 'b':
			act = 4;
			break;
		case 'v':
			act = 5;
			break;

	}
	total += distance_matrix[prev][act];
	prev = act;
    }

    fclose(fp);
    printf("Distanza totale: %llu\n", (unsigned long long)total);
    return EXIT_SUCCESS;
}
