#include <stdio.h>

#define MONTHS 12
#define HOUSES 3

int main(void)
{
    int units[MONTHS] = {0};
    int society[HOUSES][MONTHS] = {
        {120, 135, 180, 240, 320, 410, 390, 360, 290, 210, 150, 130},
        { 95, 110, 160, 220, 300, 380, 420, 400, 310, 200, 140, 100},
        {150, 170, 210, 280, 350, 430, 450, 410, 330, 260, 190, 160}
    };
    int i, row, col;
    int total = 0;
    int high_month = 0, low_month = 0, above_300 = 0;
    int row_total, month_total;
    int best_month = 0, best_total = 0;

    /* Read the 12 monthly readings */
    for (i = 0; i < MONTHS; i++) {
        printf("Units for month %d (80-450): ", i + 1);
        scanf("%d", &units[i]);
    }

    printf("\n");
    for (i = 0; i < MONTHS; i++) {
        printf("Month %d: %d units\n", i + 1, units[i]);
        total += units[i];
    }
    printf("Yearly total: %d\n", total);
    printf("Average: %.2f\n", (double)total / MONTHS);

    /* One loop: highest, lowest and months above 300.
       high_month and low_month start at the first element. */
    for (i = 0; i < MONTHS; i++) {
        if (units[i] > units[high_month]) {
            high_month = i;
        }
        if (units[i] < units[low_month]) {
            low_month = i;
        }
        if (units[i] > 300) {
            above_300++;
        }
    }
    printf("Highest: month %d (%d units)\n", high_month + 1, units[high_month]);
    printf("Lowest: month %d (%d units)\n", low_month + 1, units[low_month]);
    printf("Months above 300 units: %d\n", above_300);

    /* Society table with each household's total */
    printf("\nHouse");
    for (col = 0; col < MONTHS; col++) {
        printf("%5d", col + 1);
    }
    printf("  Total\n");

    for (row = 0; row < HOUSES; row++) {
        row_total = 0;
        printf("%5d", row + 1);
        for (col = 0; col < MONTHS; col++) {
            printf("%5d", society[row][col]);
            row_total += society[row][col];
        }
        printf("%7d\n", row_total);
    }

    /* Column totals: outer loop runs over months.
       Hand check:
       Month 1: 120 + 95 + 150 = 365
       Month 7: 390 + 420 + 450 = 1260 */
    printf("Total");
    for (col = 0; col < MONTHS; col++) {
        month_total = 0;
        for (row = 0; row < HOUSES; row++) {
            month_total += society[row][col];
        }
        printf("%5d", month_total);
        if (month_total > best_total) {
            best_total = month_total;
            best_month = col;
        }
    }
    printf("\nHighest society usage: month %d (%d units)\n", best_month + 1, best_total);

    return 0;
}
