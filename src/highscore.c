#include "snake.h"

#include <stdio.h>

int load_high_score(const char *path) {
    if (!path) {
        return 0;
    }

    FILE *fp = fopen(path, "r");
    if (!fp) {
        return 0;
    }

    int score = 0;
    if (fscanf(fp, "%d", &score) != 1 || score < 0) {
        score = 0;
    }
    fclose(fp);
    return score;
}

void save_high_score(const char *path, int score) {
    if (!path || score < 0) {
        return;
    }

    FILE *fp = fopen(path, "w");
    if (!fp) {
        return;
    }

    fprintf(fp, "%d\n", score);
    fclose(fp);
}
