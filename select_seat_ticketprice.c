#include <stdio.h>

#define ROWS 5
#define COLS 8
#define FILE_NAME "seats.txt"
#define MAP_FILE "seatmap.txt"

int seats[ROWS][COLS];

void loadseats() {
    int r, c;
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        return;
    }
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            if (fscanf(fp, "%d", &seats[r][c]) != 1) {
                seats[r][c] = 0;
            }
        }
    }
    fclose(fp);
}

void saveseats() {
    int r, c;
    FILE *fp = fopen(FILE_NAME, "w");
    FILE *mp = fopen(MAP_FILE, "w");
    if (fp == NULL || mp == NULL) {
        printf("File save kora gelo na!\n");
        if (fp) fclose(fp);
        if (mp) fclose(mp);
        return;
    }
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            fprintf(fp, "%d ", seats[r][c]);
            if (seats[r][c] == 0)
                fprintf(mp, "[%c%d] ", 'A' + r, c + 1);
            else
                fprintf(mp, "[XX] ");
        }
        fprintf(fp, "\n");
        fprintf(mp, "\n");
    }
    fclose(fp);
    fclose(mp);
}

void showseats() {
    int r, c;
    printf("\n");
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            if (seats[r][c] == 0)
                printf("[%c%d] ", 'A' + r, c + 1);
            else
                printf("[XX] ");
        }
        printf("\n");
    }
}

int isavailable(int r, int c) {
    return seats[r][c] == 0;
}

float calculateprice(float base) {
    return base;
}

float bookseat(float baseprice) {
    char line[100];
    char row;
    int col, r, c, n;
    int booked = 0;
    float total = 0;
    char *p;

    showseats();
    printf("\nEnter seats (example: A1 A2 B4): ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }

    p = line;
    while (sscanf(p, " %c%d%n", &row, &col, &n) == 2) {
        p += n;
        if (row >= 'a' && row <= 'z') {
            row = row - 32;
        }
        r = row - 'A';
        c = col - 1;

        if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
            printf("%c%d: Invalid seat!\n", row, col);
            continue;
        }
        if (isavailable(r, c) == 0) {
            printf("%c%d: Seat already booked!\n", row, col);
            continue;
        }

        seats[r][c] = 1;
        booked++;
        total += calculateprice(baseprice);
        printf("Seat %c%d booked! price = %.2f taka\n", row, col, calculateprice(baseprice));
    }

    if (booked > 0) {
        saveseats();
        printf("Seat map updated in %s\n", MAP_FILE);
    }

    return total;
}

int main() {
    loadseats();
    float price = bookseat(400);
    printf("Total: %.2f taka\n", price);
    return 0;
}
