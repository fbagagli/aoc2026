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

void print_array(const int *arr, size_t n) {
    printf("[");
    for (size_t i = 0; i < n; i++) {
        printf("%d%s", arr[i], (i + 1 < n) ? ", " : "");
    }
    printf("]\n");
}

int move_set[N_WAY] = {0};

int max_distance(int from, int *to) {
    int possible_moves[N_WAY] = {0};
    // computing possible moves
    for (int i = 0; i < N_WAY; i++) {
        if (move_set[i] > 0) {
            possible_moves[i] = distance_matrix[from][i];
        } else {
            possible_moves[i] = 0;
        }
    }
    //printf("possible moves: ");
    //print_array(possible_moves, N_WAY);
    // searching
    int max_id = 0;
    for (int i = 0; i < N_WAY; i++) {
        if (possible_moves[i] > possible_moves[max_id]) {
            max_id = i;
        }
    }
    if (possible_moves[max_id] == 0) {
        return 0;
    }

    move_set[max_id]--;
    *to = max_id;
    return distance_matrix[from][max_id];
}

uint64_t extended_distance(void) {
    uint64_t dist = 0;
    int pos = 0;
    int max_dist;
    do {
        max_dist = max_distance(pos, &pos);
        dist += max_dist;
    } while (max_dist > 0);

    return dist;
}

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
        move_set[act]++;
        total += distance_matrix[prev][act];
        prev = act;
    }

    fclose(fp);
    printf("Distanza totale: %llu\n", (unsigned long long)total);
    printf("Distanza estesa: %llu\n", (unsigned long long)extended_distance());

    return EXIT_SUCCESS;
}
